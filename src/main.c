// Lantern Depths prototype expansion
// Adds dynamic room lighting, braziers, darkness pressure, and checkpoint recovery.

#include <gb/gb.h>
#include <stdint.h>

#include "sprites.h"
#include "tiles.h"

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

#define WORLD_ROOM_WIDTH 2
#define WORLD_ROOM_HEIGHT 2

#define MODE_WIDE 0
#define MODE_NARROW 1

#define FACE_DOWN  0
#define FACE_UP    1
#define FACE_LEFT  2
#define FACE_RIGHT 3

#define PULSE_DURATION 8
#define PULSE_COOLDOWN_TICKS 20
#define OIL_PULSE_COST 5
#define DARKNESS_DAMAGE_TICKS 120
#define PLAYER_HIT_COOLDOWN 45
#define ENEMY_COUNT 2
#define DROP_COUNT 2
#define ENEMY_SPEED 1
#define ENEMY_CHASE_RANGE 6
#define OIL_DROP_VALUE 10
#define TIMED_SWITCH_TICKS 180

static const uint8_t enemy_spawn_active[ROOM_COUNT][ENEMY_COUNT] = {
    {1, 0},
    {1, 1},
    {1, 0},
    {1, 1}
};

static const uint8_t enemy_spawn_x[ROOM_COUNT][ENEMY_COUNT] = {
    {112, 0},
    {32, 112},
    {136, 0},
    {24, 120}
};

static const uint8_t enemy_spawn_y[ROOM_COUNT][ENEMY_COUNT] = {
    {48, 0},
    {88, 40},
    {24, 0},
    {24, 96}
};

static uint8_t player_x = 72;
static uint8_t player_y = 56;
static uint8_t player_hearts = PLAYER_HEARTS_MAX;
static uint8_t player_oil = PLAYER_OIL_MAX;
static uint8_t player_mode = MODE_WIDE;
static uint8_t player_facing = FACE_DOWN;

static uint8_t room_x = 0;
static uint8_t room_y = 0;

static uint8_t checkpoint_room_x = 0;
static uint8_t checkpoint_room_y = 0;
static uint8_t checkpoint_player_x = 72;
static uint8_t checkpoint_player_y = 56;

static uint8_t prev_jpad = 0;
static uint8_t walk_frame = 0;
static uint8_t walk_tick = 0;
static uint8_t pulse_timer = 0;
static uint8_t pulse_cooldown = 0;
static uint8_t oil_drain_tick = 0;
static uint8_t darkness_tick = 0;
static uint8_t player_hit_cooldown = 0;
static uint8_t enemy_x[ENEMY_COUNT];
static uint8_t enemy_y[ENEMY_COUNT];
static uint8_t enemy_active[ENEMY_COUNT];
static uint8_t enemy_anim_tick[ENEMY_COUNT];
static uint8_t enemy_anim_frame[ENEMY_COUNT];
static uint8_t drop_x[DROP_COUNT];
static uint8_t drop_y[DROP_COUNT];
static uint8_t drop_active[DROP_COUNT];
static uint8_t room_switch_active[ROOM_COUNT];
static uint8_t room_switch_timer[ROOM_COUNT];

static uint8_t last_render_room = 0xFF;
static uint8_t last_render_tx = 0xFF;
static uint8_t last_render_ty = 0xFF;
static uint8_t last_render_mode = 0xFF;
static uint8_t last_render_facing = 0xFF;
static uint8_t last_render_range = 0xFF;
static uint8_t last_render_pulse = 0xFF;
static uint8_t last_render_switch = 0xFF;

static uint8_t hud_row[ROOM_TILE_WIDTH];
static uint8_t room_row[ROOM_TILE_WIDTH];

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
    return (room_y * WORLD_ROOM_WIDTH) + room_x;
}

static uint8_t current_room_tile(uint8_t tx, uint8_t ty) {
    return room_maps[current_room_index()][ty][tx];
}

static uint8_t current_room_switch_active(void) {
    uint8_t room_index = current_room_index();
    return room_switch_active[room_index] || room_switch_timer[room_index];
}

static uint8_t player_center_tx(void) {
    return (player_x + 8U) >> 3;
}

static uint8_t player_center_ty(void) {
    return (player_y + 8U) >> 3;
}

static uint8_t digit_tile(uint8_t value) {
    return TILE_UI_0 + value;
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
    uint8_t i;
    uint8_t oil_segments = (player_oil + 24U) / 25U;
    uint8_t timer_segments = current_room_timer_segments();

    for (i = 0; i < ROOM_TILE_WIDTH; i++) {
        hud_row[i] = TILE_UI_BLANK;
    }

    for (i = 0; i < PLAYER_HEARTS_MAX; i++) {
        hud_row[i] = (i < player_hearts) ? TILE_UI_HEART : TILE_UI_EMPTY;
    }

    hud_row[6] = TILE_UI_O;
    hud_row[7] = TILE_UI_I;
    hud_row[8] = TILE_UI_L;
    hud_row[10] = digit_tile(player_oil / 100U);
    hud_row[11] = digit_tile((player_oil / 10U) % 10U);
    hud_row[12] = digit_tile(player_oil % 10U);
    hud_row[14] = (player_mode == MODE_WIDE) ? TILE_UI_W : TILE_UI_N;

    for (i = 0; i < 4; i++) {
        uint8_t fill = (timer_segments != 0) ? timer_segments : oil_segments;
        hud_row[16 + i] = (i < fill) ? TILE_UI_FULL : TILE_UI_EMPTY;
    }

    set_bkg_tiles(0, 0, ROOM_TILE_WIDTH, 1, hud_row);
}

static uint8_t light_range_for_current_state(void) {
    if (player_oil == 0) {
        return 0;
    }

    if (player_mode == MODE_WIDE) {
        if (player_oil > 75) return 4;
        if (player_oil > 50) return 3;
        if (player_oil > 25) return 2;
        return 1;
    }

    if (player_oil > 75) return 6;
    if (player_oil > 50) return 5;
    if (player_oil > 25) return 4;
    return 3;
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
    uint8_t cx = player_center_tx();
    uint8_t cy = player_center_ty();
    uint8_t range = light_range_for_current_state();

    if (range == 0) {
        return 0;
    }

    if (player_mode == MODE_WIDE) {
        uint8_t dx = abs_diff_u8(tx, cx);
        uint8_t dy = abs_diff_u8(ty, cy);
        uint8_t dist = (dx > dy) ? dx : dy;

        if (dist > range) return 0;
        if (dist <= 1) return 3;
        if (dist == 2) return 2;
        return 1;
    } else {
        uint8_t forward;
        uint8_t side;
        uint8_t max_side;

        switch (player_facing) {
            case FACE_UP:
                if (ty > cy) return 0;
                forward = cy - ty;
                side = abs_diff_u8(tx, cx);
                break;
            case FACE_DOWN:
                if (ty < cy) return 0;
                forward = ty - cy;
                side = abs_diff_u8(tx, cx);
                break;
            case FACE_LEFT:
                if (tx > cx) return 0;
                forward = cx - tx;
                side = abs_diff_u8(ty, cy);
                break;
            default:
                if (tx < cx) return 0;
                forward = tx - cx;
                side = abs_diff_u8(ty, cy);
                break;
        }

        if (forward > range) return 0;
        max_side = (forward + 1U) >> 1;
        if (side > max_side) return 0;
        if (forward <= 1) return 3;
        if (forward <= 3) return 2;
        return 1;
    }
}

static uint8_t pulse_light_level(uint8_t tx, uint8_t ty) {
    uint8_t cx;
    uint8_t cy;
    uint8_t dx;
    uint8_t dy;
    uint8_t dist;

    if (pulse_timer == 0) {
        return 0;
    }

    cx = player_center_tx();
    cy = player_center_ty();
    dx = abs_diff_u8(tx, cx);
    dy = abs_diff_u8(ty, cy);
    dist = (dx > dy) ? dx : dy;

    if (dist <= 3) return 3;
    return 0;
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

static uint8_t display_tile_for(uint8_t logic_tile, uint8_t light_level) {
    switch (logic_tile) {
        case LOGIC_WALL:
            if (light_level >= 2) return TILE_WALL_LIT;
            if (light_level == 1) return TILE_WALL_DIM;
            return TILE_WALL_DARK;
        case LOGIC_WALL_TOP:
            if (light_level >= 2) return TILE_WALL_TOP_LIT;
            if (light_level == 1) return TILE_WALL_TOP_DIM;
            return TILE_WALL_TOP_DARK;
        case LOGIC_BRAZIER:
            if (light_level >= 2) return TILE_BRAZIER_LIT;
            if (light_level == 1) return TILE_BRAZIER_DIM;
            return TILE_BRAZIER_DARK;
        case LOGIC_SWITCH:
        case LOGIC_TIMER_SWITCH:
            if (current_room_switch_active()) {
                if (light_level >= 2) return TILE_SWITCH_ON_LIT;
                if (light_level == 1) return TILE_SWITCH_ON_DIM;
                return TILE_SWITCH_ON_DARK;
            }
            if (light_level >= 2) return TILE_SWITCH_OFF_LIT;
            if (light_level == 1) return TILE_SWITCH_OFF_DIM;
            return TILE_SWITCH_OFF_DARK;
        case LOGIC_GATE:
            if (current_room_switch_active()) {
                if (light_level >= 2) return TILE_GATE_OPEN_LIT;
                if (light_level == 1) return TILE_GATE_OPEN_DIM;
                return TILE_GATE_OPEN_DARK;
            }
            if (light_level >= 2) return TILE_GATE_CLOSED_LIT;
            if (light_level == 1) return TILE_GATE_CLOSED_DIM;
            return TILE_GATE_CLOSED_DARK;
        default:
            if (light_level >= 2) return TILE_FLOOR_LIT;
            if (light_level == 1) return TILE_FLOOR_DIM;
            return TILE_FLOOR_DARK;
    }
}

static void render_room(void) {
    uint8_t y;
    uint8_t x;

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            room_row[x] = display_tile_for(current_room_tile(x, y), light_level_at(x, y));
        }
        set_bkg_tiles(0, y + 1U, ROOM_TILE_WIDTH, 1, room_row);
    }
}

static void refresh_room_render(uint8_t force) {
    uint8_t room_index = current_room_index();
    uint8_t tx = player_center_tx();
    uint8_t ty = player_center_ty();
    uint8_t range = light_range_for_current_state();
    uint8_t pulse_active = (pulse_timer != 0);
    uint8_t switch_active = current_room_switch_active();

    if (force ||
        room_index != last_render_room ||
        tx != last_render_tx ||
        ty != last_render_ty ||
        player_mode != last_render_mode ||
        player_facing != last_render_facing ||
        range != last_render_range ||
        pulse_active != last_render_pulse ||
        switch_active != last_render_switch) {
        render_room();
        last_render_room = room_index;
        last_render_tx = tx;
        last_render_ty = ty;
        last_render_mode = player_mode;
        last_render_facing = player_facing;
        last_render_range = range;
        last_render_pulse = pulse_active;
        last_render_switch = switch_active;
    }
}

static uint8_t is_walkable(uint8_t px, uint8_t py) {
    uint8_t tx = px >> 3;
    uint8_t ty = py >> 3;
    uint8_t tile;

    if (tx >= ROOM_TILE_WIDTH || ty >= ROOM_TILE_HEIGHT) {
        return 0;
    }

    tile = current_room_tile(tx, ty);
    if (tile == LOGIC_FLOOR || tile == LOGIC_SWITCH || tile == LOGIC_TIMER_SWITCH) {
        return 1;
    }
    if (tile == LOGIC_GATE && current_room_switch_active()) {
        return 1;
    }
    return 0;
}

static uint8_t can_move(uint8_t px, uint8_t py) {
    uint8_t left = px + 2;
    uint8_t right = px + 13;
    uint8_t top = py + 4;
    uint8_t bottom = py + 15;

    return is_walkable(left, top) &&
           is_walkable(right, top) &&
           is_walkable(left, bottom) &&
           is_walkable(right, bottom);
}

static uint8_t player_frame_base(void) {
    switch (player_facing) {
        case FACE_UP:
            return (walk_frame == 0) ? (WREN_FRAME_UP_IDLE * PLAYER_FRAME_TILE_COUNT)
                                     : (WREN_FRAME_UP_WALK * PLAYER_FRAME_TILE_COUNT);
        case FACE_LEFT:
            return (walk_frame == 0) ? (WREN_FRAME_LEFT_IDLE * PLAYER_FRAME_TILE_COUNT)
                                     : (WREN_FRAME_LEFT_WALK * PLAYER_FRAME_TILE_COUNT);
        case FACE_RIGHT:
            return (walk_frame == 0) ? (WREN_FRAME_RIGHT_IDLE * PLAYER_FRAME_TILE_COUNT)
                                     : (WREN_FRAME_RIGHT_WALK * PLAYER_FRAME_TILE_COUNT);
        default:
            return (walk_frame == 0) ? (WREN_FRAME_DOWN_IDLE * PLAYER_FRAME_TILE_COUNT)
                                     : (WREN_FRAME_DOWN_WALK * PLAYER_FRAME_TILE_COUNT);
    }
}

static void update_sprite_tiles(void) {
    uint8_t base = player_frame_base();

    set_sprite_tile(0, base);
    set_sprite_tile(1, base + 1);
    set_sprite_tile(2, base + 2);
    set_sprite_tile(3, base + 3);
}

static void update_player_sprites(void) {
    uint8_t sx = player_x + SPRITE_OFFSET_X;
    uint8_t sy = player_y + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y;

    move_sprite(0, sx, sy);
    move_sprite(1, sx + 8, sy);
    move_sprite(2, sx, sy + 8);
    move_sprite(3, sx + 8, sy + 8);
}

static void update_pulse_sprites(void) {
    uint8_t center_x = player_x + SPRITE_OFFSET_X + 8;
    uint8_t center_y = player_y + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y + 8;

    if (pulse_timer == 0) {
        move_sprite(4, 0, 0);
        move_sprite(5, 0, 0);
        move_sprite(6, 0, 0);
        move_sprite(7, 0, 0);
        return;
    }

    move_sprite(4, center_x, center_y - 16);
    move_sprite(5, center_x, center_y + 8);
    move_sprite(6, center_x - 12, center_y - 4);
    move_sprite(7, center_x + 12, center_y - 4);
}

static void load_room_enemies(void) {
    uint8_t i;
    uint8_t room_index = current_room_index();

    for (i = 0; i < ENEMY_COUNT; i++) {
        enemy_active[i] = enemy_spawn_active[room_index][i];
        enemy_x[i] = enemy_spawn_x[room_index][i];
        enemy_y[i] = enemy_spawn_y[room_index][i];
        enemy_anim_tick[i] = 0;
        enemy_anim_frame[i] = 0;
        drop_active[i] = 0;
        drop_x[i] = 0;
        drop_y[i] = 0;
    }
}

static void spawn_oil_drop(uint8_t px, uint8_t py) {
    uint8_t i;

    for (i = 0; i < DROP_COUNT; i++) {
        if (!drop_active[i]) {
            drop_active[i] = 1;
            drop_x[i] = px;
            drop_y[i] = py;
            return;
        }
    }
}

static uint8_t enemy_can_move_to(uint8_t enemy_index, uint8_t new_x, uint8_t new_y) {
    uint8_t i;
    uint8_t dx;
    uint8_t dy;

    if (!is_walkable(new_x + 4U, new_y + 4U)) {
        return 0;
    }

    for (i = 0; i < ENEMY_COUNT; i++) {
        if (i != enemy_index && enemy_active[i]) {
            dx = abs_diff_u8(new_x, enemy_x[i]);
            dy = abs_diff_u8(new_y, enemy_y[i]);
            if (dx < 8U && dy < 8U) {
                return 0;
            }
        }
    }

    return 1;
}

static void move_enemy_axis(uint8_t enemy_index, int8_t step_x, int8_t step_y) {
    uint8_t next_x = enemy_x[enemy_index];
    uint8_t next_y = enemy_y[enemy_index];

    if (step_x < 0 && next_x > 0) next_x--;
    if (step_x > 0 && next_x < ROOM_MAX_PLAYER_X) next_x++;
    if (step_y < 0 && next_y > 0) next_y--;
    if (step_y > 0 && next_y < ROOM_MAX_PLAYER_Y) next_y++;

    if ((step_x != 0) && enemy_can_move_to(enemy_index, next_x, enemy_y[enemy_index])) {
        enemy_x[enemy_index] = next_x;
    }
    if ((step_y != 0) && enemy_can_move_to(enemy_index, enemy_x[enemy_index], next_y)) {
        enemy_y[enemy_index] = next_y;
    }
}

static void update_enemy_ai(void) {
    uint8_t i;
    uint8_t player_tx = player_center_tx();
    uint8_t player_ty = player_center_ty();

    for (i = 0; i < ENEMY_COUNT; i++) {
        uint8_t enemy_tx;
        uint8_t enemy_ty;
        uint8_t light;
        uint8_t dist;
        int8_t step_x = 0;
        int8_t step_y = 0;

        if (!enemy_active[i]) {
            continue;
        }

        enemy_tx = (enemy_x[i] + 4U) >> 3;
        enemy_ty = (enemy_y[i] + 4U) >> 3;
        light = light_level_at(enemy_tx, enemy_ty);
        dist = tile_distance(enemy_tx, enemy_ty, player_tx, player_ty);

        if (light >= 2U) {
            if (enemy_x[i] < player_x) step_x = -ENEMY_SPEED;
            else if (enemy_x[i] > player_x) step_x = ENEMY_SPEED;

            if (enemy_y[i] < player_y) step_y = -ENEMY_SPEED;
            else if (enemy_y[i] > player_y) step_y = ENEMY_SPEED;
        } else if (dist <= ENEMY_CHASE_RANGE) {
            if (enemy_x[i] < player_x) step_x = ENEMY_SPEED;
            else if (enemy_x[i] > player_x) step_x = -ENEMY_SPEED;

            if (enemy_y[i] < player_y) step_y = ENEMY_SPEED;
            else if (enemy_y[i] > player_y) step_y = -ENEMY_SPEED;
        }

        move_enemy_axis(i, step_x, step_y);

        enemy_anim_tick[i]++;
        if (enemy_anim_tick[i] >= 12U) {
            enemy_anim_tick[i] = 0;
            enemy_anim_frame[i] ^= 1U;
        }
    }
}

static void update_enemy_sprites(void) {
    uint8_t i;
    uint8_t sprite_id;

    for (i = 0; i < ENEMY_COUNT; i++) {
        sprite_id = 8U + (i * 2U);

        if (!enemy_active[i]) {
            hide_sprite_pair(sprite_id);
            continue;
        }

        set_sprite_tile(sprite_id, ENEMY_TILE_INDEX + enemy_anim_frame[i]);
        set_sprite_tile(sprite_id + 1U, ENEMY_TILE_INDEX + enemy_anim_frame[i]);
        move_sprite(sprite_id, enemy_x[i] + SPRITE_OFFSET_X, enemy_y[i] + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y);
        move_sprite(sprite_id + 1U, enemy_x[i] + SPRITE_OFFSET_X, enemy_y[i] + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y);
    }
}

static void update_drop_sprites(void) {
    uint8_t i;
    uint8_t sprite_id;

    for (i = 0; i < DROP_COUNT; i++) {
        sprite_id = 12U + i;

        if (!drop_active[i]) {
            hide_sprite_single(sprite_id);
            continue;
        }

        set_sprite_tile(sprite_id, DROP_TILE_INDEX);
        move_sprite(sprite_id, drop_x[i] + SPRITE_OFFSET_X + 4U, drop_y[i] + SPRITE_OFFSET_Y + PLAYFIELD_OFFSET_Y + 4U);
    }
}

static void damage_player(uint8_t amount) {
    if (player_hit_cooldown != 0) {
        return;
    }

    if (amount >= player_hearts) {
        player_hearts = 0;
    } else {
        player_hearts -= amount;
    }

    player_hit_cooldown = PLAYER_HIT_COOLDOWN;
    update_hud();

    if (player_hearts == 0) {
        respawn_at_checkpoint();
    }
}

static void apply_pulse_to_enemies(void) {
    uint8_t i;
    uint8_t player_tx = player_center_tx();
    uint8_t player_ty = player_center_ty();

    for (i = 0; i < ENEMY_COUNT; i++) {
        uint8_t enemy_tx;
        uint8_t enemy_ty;

        if (!enemy_active[i]) {
            continue;
        }

        enemy_tx = (enemy_x[i] + 4U) >> 3;
        enemy_ty = (enemy_y[i] + 4U) >> 3;

        if (tile_distance(enemy_tx, enemy_ty, player_tx, player_ty) <= 3U) {
            spawn_oil_drop(enemy_x[i], enemy_y[i]);
            enemy_active[i] = 0;
        }
    }
}

static void apply_pulse_to_switches(void) {
    uint8_t x;
    uint8_t y;
    uint8_t player_tx = player_center_tx();
    uint8_t player_ty = player_center_ty();
    uint8_t room_index = current_room_index();

    if (room_switch_active[room_index]) {
        return;
    }

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            uint8_t tile = current_room_tile(x, y);

            if (tile_distance(x, y, player_tx, player_ty) > 3U) {
                continue;
            }

            if (tile == LOGIC_SWITCH) {
                room_switch_active[room_index] = 1;
                last_render_room = 0xFF;
                return;
            }

            if (tile == LOGIC_TIMER_SWITCH) {
                room_switch_timer[room_index] = TIMED_SWITCH_TICKS;
                last_render_room = 0xFF;
                return;
            }
        }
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
                last_render_room = 0xFF;
            }
        }
    }

    if (old_segments != current_room_timer_segments()) {
        update_hud();
    }
}

static void update_drop_pickups(void) {
    uint8_t i;

    for (i = 0; i < DROP_COUNT; i++) {
        uint8_t dx;
        uint8_t dy;

        if (!drop_active[i]) {
            continue;
        }

        dx = abs_diff_u8(player_x, drop_x[i]);
        dy = abs_diff_u8(player_y, drop_y[i]);

        if (dx < 12U && dy < 12U) {
            drop_active[i] = 0;
            if (player_oil <= (PLAYER_OIL_MAX - OIL_DROP_VALUE)) {
                player_oil += OIL_DROP_VALUE;
            } else {
                player_oil = PLAYER_OIL_MAX;
            }
            update_hud();
        }
    }
}

static void update_enemy_collisions(void) {
    uint8_t i;

    for (i = 0; i < ENEMY_COUNT; i++) {
        uint8_t dx;
        uint8_t dy;

        if (!enemy_active[i]) {
            continue;
        }

        dx = abs_diff_u8(player_x, enemy_x[i]);
        dy = abs_diff_u8(player_y, enemy_y[i]);

        if (dx < 12U && dy < 12U) {
            damage_player(1U);
            return;
        }
    }
}

static void update_animation(uint8_t moved) {
    if (moved) {
        walk_tick++;
        if (walk_tick >= 8) {
            walk_tick = 0;
            walk_frame ^= 1;
        }
    } else {
        walk_tick = 0;
        walk_frame = 0;
    }
}

static void load_room(void) {
    load_room_enemies();
    last_render_room = 0xFF;
    refresh_room_render(1);
    update_hud();
}

static void update_lantern(void) {
    uint8_t drain_limit;

    if (player_oil == 0) {
        return;
    }

    drain_limit = (player_mode == MODE_WIDE) ? 60U : 90U;
    oil_drain_tick++;

    if (oil_drain_tick >= drain_limit) {
        oil_drain_tick = 0;
        player_oil--;
        update_hud();
    }
}

static void trigger_pulse(void) {
    if (pulse_cooldown != 0 || player_oil < OIL_PULSE_COST) {
        return;
    }

    player_oil -= OIL_PULSE_COST;
    pulse_timer = PULSE_DURATION;
    pulse_cooldown = PULSE_COOLDOWN_TICKS;
    apply_pulse_to_switches();
    apply_pulse_to_enemies();
    update_hud();
}

static uint8_t in_vertical_doorway(void) {
    uint8_t center_y = player_y + 8;
    return (center_y >= 56 && center_y <= 80);
}

static uint8_t in_horizontal_doorway(void) {
    uint8_t center_x = player_x + 8;
    return (center_x >= 76 && center_x <= 84);
}

static uint8_t try_room_transition(void) {
    if (player_x == 0 && room_x > 0 && in_vertical_doorway()) {
        room_x--;
        player_x = ROOM_ENTER_FROM_RIGHT_X;
        load_room();
        return 1;
    }

    if (player_x >= ROOM_MAX_PLAYER_X && room_x + 1 < WORLD_ROOM_WIDTH && in_vertical_doorway()) {
        room_x++;
        player_x = PLAYER_SPEED;
        load_room();
        return 1;
    }

    if (player_y == 0 && room_y > 0 && in_horizontal_doorway()) {
        room_y--;
        player_y = ROOM_ENTER_FROM_BOTTOM_Y;
        load_room();
        return 1;
    }

    if (player_y >= ROOM_MAX_PLAYER_Y && room_y + 1 < WORLD_ROOM_HEIGHT && in_horizontal_doorway()) {
        room_y++;
        player_y = PLAYER_SPEED;
        load_room();
        return 1;
    }

    return 0;
}

static uint8_t brazier_is_nearby(void) {
    uint8_t px = player_center_tx();
    uint8_t py = player_center_ty();
    uint8_t x;
    uint8_t y;

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            if (current_room_tile(x, y) == LOGIC_BRAZIER) {
                uint8_t dx = abs_diff_u8(px, x);
                uint8_t dy = abs_diff_u8(py, y);
                if ((dx + dy) <= 1U) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

static void use_brazier(void) {
    if (!brazier_is_nearby()) {
        return;
    }

    player_hearts = PLAYER_HEARTS_MAX;
    player_oil = PLAYER_OIL_MAX;
    checkpoint_room_x = room_x;
    checkpoint_room_y = room_y;
    checkpoint_player_x = player_x;
    checkpoint_player_y = player_y;
    darkness_tick = 0;
    pulse_timer = PULSE_DURATION;
    update_hud();
}

static void respawn_at_checkpoint(void) {
    room_x = checkpoint_room_x;
    room_y = checkpoint_room_y;
    player_x = checkpoint_player_x;
    player_y = checkpoint_player_y;
    player_hearts = 3;
    player_oil = 50;
    player_mode = MODE_WIDE;
    pulse_timer = 0;
    pulse_cooldown = 0;
    darkness_tick = 0;
    oil_drain_tick = 0;
    player_hit_cooldown = 0;
    load_room();
    update_player_sprites();
    update_pulse_sprites();
    update_enemy_sprites();
    update_drop_sprites();
}

static void update_darkness_pressure(void) {
    if (light_level_at(player_center_tx(), player_center_ty()) == 0) {
        darkness_tick++;
        if (darkness_tick >= DARKNESS_DAMAGE_TICKS) {
            darkness_tick = 0;
            if (player_hearts != 0) {
                damage_player(1U);
            }
        }
    } else {
        darkness_tick = 0;
    }
}

static void init_gfx(void) {
    uint8_t i;

    DISPLAY_OFF;

    set_bkg_data(0, BG_TILE_COUNT, bg_tiles);
    set_sprite_data(0, WREN_SPRITE_COUNT, wren_sprites);

    update_sprite_tiles();
    for (i = 4; i < 8; i++) {
        set_sprite_tile(i, PULSE_TILE_INDEX);
    }
    for (i = 0; i < ENEMY_COUNT; i++) {
        uint8_t sprite_id = 8U + (i * 2U);
        set_sprite_tile(sprite_id, ENEMY_TILE_INDEX);
        set_sprite_tile(sprite_id + 1U, ENEMY_TILE_INDEX);
    }
    for (i = 0; i < DROP_COUNT; i++) {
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

void main(void) {
    uint8_t jpad;
    uint8_t new_x;
    uint8_t new_y;
    uint8_t old_x;
    uint8_t old_y;
    uint8_t moved;

    init_gfx();

    while (1) {
        jpad = joypad();
        new_x = player_x;
        new_y = player_y;
        old_x = player_x;
        old_y = player_y;

        if (jpad & J_UP) {
            new_y -= PLAYER_SPEED;
            player_facing = FACE_UP;
        } else if (jpad & J_DOWN) {
            new_y += PLAYER_SPEED;
            player_facing = FACE_DOWN;
        }

        if (jpad & J_LEFT) {
            new_x -= PLAYER_SPEED;
            player_facing = FACE_LEFT;
        } else if (jpad & J_RIGHT) {
            new_x += PLAYER_SPEED;
            player_facing = FACE_RIGHT;
        }

        if ((jpad & J_SELECT) && !(prev_jpad & J_SELECT)) {
            player_mode = (player_mode == MODE_WIDE) ? MODE_NARROW : MODE_WIDE;
            update_hud();
        }

        if ((jpad & J_A) && !(prev_jpad & J_A)) {
            trigger_pulse();
        }

        if ((jpad & J_B) && !(prev_jpad & J_B)) {
            use_brazier();
        }

        if (can_move(new_x, player_y)) {
            player_x = new_x;
        }
        if (can_move(player_x, new_y)) {
            player_y = new_y;
        }

        try_room_transition();

        moved = (player_x != old_x) || (player_y != old_y);

        update_animation(moved);
        update_sprite_tiles();
        update_player_sprites();

        if (pulse_timer != 0) {
            pulse_timer--;
        }
        if (pulse_cooldown != 0) {
            pulse_cooldown--;
        }
        if (player_hit_cooldown != 0) {
            player_hit_cooldown--;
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
        vsync();
    }
}
