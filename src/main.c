#pragma bank 0

// Lantern Depths prototype expansion
// Adds dynamic room lighting, braziers, darkness pressure, and checkpoint recovery.

#include <gb/gb.h>
#include <stdint.h>

#include "actors/prototype_enemies.h"
#include "engine/game_loop.h"
#include "gameplay/lantern.h"
#include "gameplay/player_state.h"
#include "render/hud.h"
#include "render/player_sprites.h"
#include "render/room_renderer.h"
#include "sprites.h"
#include "tiles.h"
#include "world/prototype_world.h"

#define SPRITE_OFFSET_X 8
#define SPRITE_OFFSET_Y 16
#define PLAYFIELD_OFFSET_Y 8

#define PLAYER_SPEED 2
#define PLAYER_WIDTH 16
#define PLAYER_HEIGHT 16
#define PLAYER_HEARTS_MAX 5
#define PLAYER_OIL_MAX 100

#define ROOM_PIXEL_WIDTH 160
#define ROOM_PIXEL_HEIGHT (ROOM_TILE_HEIGHT * 8)
#define ROOM_MAX_PLAYER_X 144U
#define ROOM_MAX_PLAYER_Y 120U
#define ROOM_ENTER_FROM_RIGHT_X 142U
#define ROOM_ENTER_FROM_BOTTOM_Y 118U

#define PULSE_DURATION 8
#define PULSE_COOLDOWN_TICKS 20
#define OIL_PULSE_COST 5
#define DARKNESS_DAMAGE_TICKS 120
#define PLAYER_HIT_COOLDOWN 45
#define ENEMY_SPEED 1
#define ENEMY_CHASE_RANGE 6
#define OIL_DROP_VALUE 10
#define TIMED_SWITCH_TICKS 180

static PlayerState player;
static uint8_t room_x = 0;
static uint8_t room_y = 0;

static uint8_t prev_jpad = 0;
static uint8_t room_switch_active[ROOM_COUNT];
static uint8_t room_switch_timer[ROOM_COUNT];

static uint8_t hud_row[ROOM_TILE_WIDTH];
static uint8_t room_row[ROOM_TILE_WIDTH];
static RoomRenderState room_render_state;
static PrototypeEnemySystem enemy_system;

static void respawn_at_checkpoint(void);

static uint8_t abs_diff_u8(uint8_t a, uint8_t b) {
    return (a > b) ? (a - b) : (b - a);
}

static void hide_sprite_pair(uint8_t first_sprite) {
    move_sprite(first_sprite, 0, 0);
    move_sprite(first_sprite + 1U, 0, 0);
}

static void hide_sprite_single(uint8_t sprite_id) {
    move_sprite(sprite_id, 0, 0);
}

static uint8_t current_room_index(void) {
    return prototype_room_index(room_x, room_y);
}

static uint8_t current_room_tile(uint8_t tx, uint8_t ty) {
    return prototype_room_tile(current_room_index(), tx, ty);
}

static uint8_t current_room_switch_active(void) {
    uint8_t room_index = current_room_index();
    return room_switch_active[room_index] || room_switch_timer[room_index];
}

static uint8_t player_center_tx(void) {
    return player_state_center_tx(&player);
}

static uint8_t player_center_ty(void) {
    return player_state_center_ty(&player);
}

static uint8_t current_room_timer_segments(void) {
    uint8_t timer = room_switch_timer[current_room_index()];

    if (timer == 0) {
        return 0;
    }

    if (timer > 135U) return 4;
    if (timer > 90U) return 3;
    if (timer > 45U) return 2;
    return 1;
}

static void apply_palettes(void) {
    BGP_REG = DMG_PALETTE(DMG_WHITE, DMG_LITE_GRAY, DMG_DARK_GRAY, DMG_BLACK);
    OBP0_REG = DMG_PALETTE(DMG_WHITE, DMG_LITE_GRAY, DMG_DARK_GRAY, DMG_BLACK);
    OBP1_REG = DMG_PALETTE(DMG_WHITE, DMG_LITE_GRAY, DMG_DARK_GRAY, DMG_BLACK);
}

static void update_hud(void) {
    uint8_t timer_segments = current_room_timer_segments();

    hud_build_row(hud_row, ROOM_TILE_WIDTH, player.hearts, PLAYER_HEARTS_MAX,
                  player.oil, player.mode, timer_segments);
    set_bkg_tiles(0, 0, ROOM_TILE_WIDTH, 1, hud_row);
}

static uint8_t light_range_for_current_state(void) {
    return lantern_light_range(player.oil, player.mode);
}

static uint8_t brazier_light_level(uint8_t tx, uint8_t ty) {
    uint8_t x;
    uint8_t y;
    uint8_t best = 0;

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            if (current_room_tile(x, y) == LOGIC_BRAZIER) {
                uint8_t dx = abs_diff_u8(tx, x);
                uint8_t dy = abs_diff_u8(ty, y);
                uint8_t dist = (dx > dy) ? dx : dy;

                if (dist == 0) {
                    return 3;
                }
                if (dist == 1 && best < 2) {
                    best = 2;
                } else if (dist == 2 && best < 1) {
                    best = 1;
                }
            }
        }
    }

    return best;
}

static uint8_t lantern_light_level(uint8_t tx, uint8_t ty) {
    return lantern_light_level_at(tx, ty,
                                  player_center_tx(), player_center_ty(),
                                  player.oil, player.mode, player.facing);
}

static uint8_t pulse_light_level(uint8_t tx, uint8_t ty) {
    return lantern_pulse_light_level_at(tx, ty,
                                        player_center_tx(), player_center_ty(),
                                        player.pulse_timer);
}

static uint8_t light_level_at(uint8_t tx, uint8_t ty) {
    uint8_t env = brazier_light_level(tx, ty);
    uint8_t lantern = lantern_light_level(tx, ty);
    uint8_t pulse = pulse_light_level(tx, ty);
    uint8_t best = env;

    if (lantern > best) best = lantern;
    if (pulse > best) best = pulse;

    return best;
}

static uint8_t tile_distance(uint8_t ax, uint8_t ay, uint8_t bx, uint8_t by) {
    uint8_t dx = abs_diff_u8(ax, bx);
    uint8_t dy = abs_diff_u8(ay, by);
    return (dx > dy) ? dx : dy;
}

static void render_room(void) {
    uint8_t y;
    uint8_t x;
    uint8_t switch_active = current_room_switch_active();

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            room_row[x] = room_render_display_tile(current_room_tile(x, y),
                                                   light_level_at(x, y),
                                                   switch_active);
        }
        set_bkg_tiles(0, y + 1U, ROOM_TILE_WIDTH, 1, room_row);
    }
}

static void refresh_room_render(uint8_t force) {
    RoomRenderSnapshot snapshot;

    snapshot.room_index = current_room_index();
    snapshot.player_tx = player_center_tx();
    snapshot.player_ty = player_center_ty();
    snapshot.player_mode = player.mode;
    snapshot.player_facing = player.facing;
    snapshot.light_range = light_range_for_current_state();
    snapshot.pulse_active = (player.pulse_timer != 0U);
    snapshot.switch_active = current_room_switch_active();

    if (room_render_needs_refresh(&room_render_state, &snapshot, force)) {
        render_room();
        room_render_record(&room_render_state, &snapshot);
    }
}

static uint8_t can_move(uint8_t px, uint8_t py) {
    return prototype_body_can_move(current_room_index(),
                                   px,
                                   py,
                                   current_room_switch_active());
}

static void update_sprite_tiles(void) {
    player_sprite_apply_tiles(player_sprite_frame_base(player.facing, player.walk_frame));
}

static void update_player_sprites(void) {
    player_sprite_move(player.x,
                       player.y,
                       SPRITE_OFFSET_X,
                       SPRITE_OFFSET_Y,
                       PLAYFIELD_OFFSET_Y);
}

static void update_pulse_sprites(void) {
    player_pulse_move(player.pulse_timer,
                      player.x,
                      player.y,
                      SPRITE_OFFSET_X,
                      SPRITE_OFFSET_Y,
                      PLAYFIELD_OFFSET_Y);
}

static void update_enemy_ai(void) {
    prototype_enemy_update_ai(&enemy_system,
                              player.x,
                              player.y,
                              player_center_tx(),
                              player_center_ty(),
                              current_room_index(),
                              current_room_switch_active(),
                              light_level_at);
}

static void update_enemy_sprites(void) {
    uint8_t i;
    uint8_t sprite_id;

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        sprite_id = 8U + (i * 2U);

        if (!prototype_enemy_is_active(&enemy_system, i)) {
            hide_sprite_pair(sprite_id);
            continue;
        }

        set_sprite_tile(sprite_id, ENEMY_TILE_INDEX + prototype_enemy_anim_frame_at(&enemy_system, i));
        set_sprite_tile(sprite_id + 1U, ENEMY_TILE_INDEX + prototype_enemy_anim_frame_at(&enemy_system, i));
        move_sprite(sprite_id,
                    prototype_enemy_x_at(&enemy_system, i) + SPRITE_OFFSET_X,
                    prototype_enemy_y_at(&enemy_system, i) + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y);
        move_sprite(sprite_id + 1U,
                    prototype_enemy_x_at(&enemy_system, i) + SPRITE_OFFSET_X,
                    prototype_enemy_y_at(&enemy_system, i) + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y);
    }
}

static void update_drop_sprites(void) {
    uint8_t i;
    uint8_t sprite_id;

    for (i = 0; i < PROTOTYPE_DROP_COUNT; i++) {
        sprite_id = 12U + i;

        if (!prototype_drop_is_active(&enemy_system, i)) {
            hide_sprite_single(sprite_id);
            continue;
        }

        set_sprite_tile(sprite_id, DROP_TILE_INDEX);
        move_sprite(sprite_id,
                    prototype_drop_x_at(&enemy_system, i) + SPRITE_OFFSET_X + 4U,
                    prototype_drop_y_at(&enemy_system, i) + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y + 4U);
    }
}

static void damage_player(uint8_t amount) {
    if (player.hit_cooldown != 0) {
        return;
    }

    if (amount >= player.hearts) {
        player.hearts = 0;
    } else {
        player.hearts -= amount;
    }

    player.hit_cooldown = PLAYER_HIT_COOLDOWN;
    update_hud();

    if (player.hearts == 0) {
        respawn_at_checkpoint();
    }
}

static void apply_pulse_to_enemies(void) {
    prototype_enemy_apply_pulse(&enemy_system, player_center_tx(), player_center_ty());
}

static void apply_pulse_to_switches(void) {
    uint8_t room_index = current_room_index();
    uint8_t trigger;

    if (room_switch_active[room_index]) {
        return;
    }

    trigger = prototype_room_pulse_trigger(room_index, player_center_tx(), player_center_ty());
    if (trigger == PROTOTYPE_TRIGGER_SWITCH) {
        room_switch_active[room_index] = 1;
        room_render_state_reset(&room_render_state);
        return;
    }

    if (trigger == PROTOTYPE_TRIGGER_TIMER_SWITCH) {
        room_switch_timer[room_index] = TIMED_SWITCH_TICKS;
        room_render_state_reset(&room_render_state);
    }
}

static void update_switch_timers(void) {
    uint8_t i;
    uint8_t room_index = current_room_index();
    uint8_t old_segments = current_room_timer_segments();

    for (i = 0; i < ROOM_COUNT; i++) {
        if (room_switch_timer[i] != 0) {
            room_switch_timer[i]--;
            if (i == room_index && room_switch_timer[i] == 0) {
                room_render_state_reset(&room_render_state);
            }
        }
    }

    if (old_segments != current_room_timer_segments()) {
        update_hud();
    }
}

static void update_drop_pickups(void) {
    uint8_t next_oil = prototype_enemy_collect_drops(&enemy_system,
                                                     player.x,
                                                     player.y,
                                                     OIL_DROP_VALUE,
                                                     player.oil,
                                                     PLAYER_OIL_MAX);

    if (next_oil != player.oil) {
        player.oil = next_oil;
        update_hud();
    }
}

static void update_enemy_collisions(void) {
    if (prototype_enemy_hits_player(&enemy_system, player.x, player.y)) {
        damage_player(1U);
    }
}

static void update_animation(uint8_t moved) {
    player_state_update_animation(&player, moved);
}

static void load_room(void) {
    prototype_enemy_reset_room(&enemy_system, current_room_index());
    room_render_state_reset(&room_render_state);
    refresh_room_render(1);
    update_hud();
}

static void update_lantern(void) {
    uint8_t drain_limit;

    if (player.oil == 0) {
        return;
    }

    drain_limit = lantern_drain_limit(player.mode);
    player.oil_drain_tick++;

    if (player.oil_drain_tick >= drain_limit) {
        player.oil_drain_tick = 0;
        player.oil--;
        update_hud();
    }
}

static void trigger_pulse(void) {
    if (player.pulse_cooldown != 0 || player.oil < OIL_PULSE_COST) {
        return;
    }

    player.oil -= OIL_PULSE_COST;
    player.pulse_timer = PULSE_DURATION;
    player.pulse_cooldown = PULSE_COOLDOWN_TICKS;
    apply_pulse_to_switches();
    apply_pulse_to_enemies();
    update_hud();
}

static uint8_t in_vertical_doorway(void) {
    uint8_t center_y = player.y + 8;
    return (center_y >= 56 && center_y <= 80);
}

static uint8_t in_horizontal_doorway(void) {
    uint8_t center_x = player.x + 8;
    return (center_x >= 76 && center_x <= 84);
}

static uint8_t try_room_transition(void) {
    if (player.x == 0 && room_x > 0 && in_vertical_doorway()) {
        room_x--;
        player.x = ROOM_ENTER_FROM_RIGHT_X;
        load_room();
        return 1;
    }

    if (player.x >= ROOM_MAX_PLAYER_X && room_x + 1 < WORLD_ROOM_WIDTH && in_vertical_doorway()) {
        room_x++;
        player.x = PLAYER_SPEED;
        load_room();
        return 1;
    }

    if (player.y == 0 && room_y > 0 && in_horizontal_doorway()) {
        room_y--;
        player.y = ROOM_ENTER_FROM_BOTTOM_Y;
        load_room();
        return 1;
    }

    if (player.y >= ROOM_MAX_PLAYER_Y && room_y + 1 < WORLD_ROOM_HEIGHT && in_horizontal_doorway()) {
        room_y++;
        player.y = PLAYER_SPEED;
        load_room();
        return 1;
    }

    return 0;
}

static void use_brazier(void) {
    if (!prototype_room_brazier_nearby(current_room_index(), player_center_tx(), player_center_ty())) {
        return;
    }

    player_state_save_checkpoint(&player,
                                 room_x,
                                 room_y,
                                 PLAYER_HEARTS_MAX,
                                 PLAYER_OIL_MAX,
                                 PULSE_DURATION);
    update_hud();
}

static void respawn_at_checkpoint(void) {
    player_state_respawn(&player, &room_x, &room_y, 3U, 50U, MODE_WIDE);
    load_room();
    update_player_sprites();
    update_pulse_sprites();
    update_enemy_sprites();
    update_drop_sprites();
}

static void update_darkness_pressure(void) {
    if (light_level_at(player_center_tx(), player_center_ty()) == 0) {
        player.darkness_tick++;
        if (player.darkness_tick >= DARKNESS_DAMAGE_TICKS) {
            player.darkness_tick = 0;
            if (player.hearts != 0) {
                damage_player(1U);
            }
        }
    } else {
        player.darkness_tick = 0;
    }
}

static void init_gfx(void) {
    uint8_t i;

    DISPLAY_OFF;
    room_render_state_reset(&room_render_state);
    player_state_init(&player, 72U, 56U, PLAYER_HEARTS_MAX, PLAYER_OIL_MAX, MODE_WIDE, FACE_DOWN);

    set_bkg_data(0, BG_TILE_COUNT, bg_tiles);
    set_sprite_data(0, WREN_SPRITE_COUNT, wren_sprites);

    update_sprite_tiles();
    for (i = 4; i < 8; i++) {
        set_sprite_tile(i, PULSE_TILE_INDEX);
    }
    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        uint8_t sprite_id = 8U + (i * 2U);
        set_sprite_tile(sprite_id, ENEMY_TILE_INDEX);
        set_sprite_tile(sprite_id + 1U, ENEMY_TILE_INDEX);
    }
    for (i = 0; i < PROTOTYPE_DROP_COUNT; i++) {
        set_sprite_tile(12U + i, DROP_TILE_INDEX);
    }

    load_room();
    update_player_sprites();
    update_pulse_sprites();
    update_enemy_sprites();
    update_drop_sprites();
    apply_palettes();

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
}

void game_init(void) {
    init_gfx();
}

void game_tick(void) {
    uint8_t jpad;
    uint8_t new_x;
    uint8_t new_y;
    uint8_t old_x;
    uint8_t old_y;
    uint8_t moved;

    jpad = joypad();
    new_x = player.x;
    new_y = player.y;
    old_x = player.x;
    old_y = player.y;

    if (jpad & J_UP) {
        new_y -= PLAYER_SPEED;
        player.facing = FACE_UP;
    } else if (jpad & J_DOWN) {
        new_y += PLAYER_SPEED;
        player.facing = FACE_DOWN;
    }

    if (jpad & J_LEFT) {
        new_x -= PLAYER_SPEED;
        player.facing = FACE_LEFT;
    } else if (jpad & J_RIGHT) {
        new_x += PLAYER_SPEED;
        player.facing = FACE_RIGHT;
    }

    if ((jpad & J_SELECT) && !(prev_jpad & J_SELECT)) {
        player_state_toggle_mode(&player);
        update_hud();
    }

    if ((jpad & J_A) && !(prev_jpad & J_A)) {
        trigger_pulse();
    }

    if ((jpad & J_B) && !(prev_jpad & J_B)) {
        use_brazier();
    }

    if (can_move(new_x, player.y)) {
        player.x = new_x;
    }
    if (can_move(player.x, new_y)) {
        player.y = new_y;
    }

    try_room_transition();

    moved = (player.x != old_x) || (player.y != old_y);

    update_animation(moved);
    update_sprite_tiles();
    update_player_sprites();

    if (player.pulse_timer != 0) {
        player.pulse_timer--;
    }
    if (player.pulse_cooldown != 0) {
        player.pulse_cooldown--;
    }
    if (player.hit_cooldown != 0) {
        player.hit_cooldown--;
    }

    update_switch_timers();
    update_lantern();
    update_enemy_ai();
    update_enemy_collisions();
    update_drop_pickups();
    update_darkness_pressure();
    update_pulse_sprites();
    update_enemy_sprites();
    update_drop_sprites();
    refresh_room_render(0);

    prev_jpad = jpad;
}
