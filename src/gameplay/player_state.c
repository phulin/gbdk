#include "player_state.h"

void player_state_init(PlayerState *player,
                       uint8_t start_x,
                       uint8_t start_y,
                       uint8_t hearts_max,
                       uint8_t oil_max,
                       uint8_t mode,
                       uint8_t facing) {
    player->x = start_x;
    player->y = start_y;
    player->hearts = hearts_max;
    player->oil = oil_max;
    player->mode = mode;
    player->facing = facing;
    player->walk_frame = 0U;
    player->walk_tick = 0U;
    player->pulse_timer = 0U;
    player->pulse_cooldown = 0U;
    player->oil_drain_tick = 0U;
    player->darkness_tick = 0U;
    player->hit_cooldown = 0U;
    player->checkpoint.room_x = 0U;
    player->checkpoint.room_y = 0U;
    player->checkpoint.player_x = start_x;
    player->checkpoint.player_y = start_y;
}

uint8_t player_state_center_tx(const PlayerState *player) {
    return (player->x + 8U) >> 3;
}

uint8_t player_state_center_ty(const PlayerState *player) {
    return (player->y + 8U) >> 3;
}

void player_state_update_animation(PlayerState *player, uint8_t moved) {
    if (moved) {
        player->walk_tick++;
        if (player->walk_tick >= 8U) {
            player->walk_tick = 0U;
            player->walk_frame ^= 1U;
        }
    } else {
        player->walk_tick = 0U;
        player->walk_frame = 0U;
    }
}

void player_state_toggle_mode(PlayerState *player) {
    player->mode = (player->mode == 0U) ? 1U : 0U;
}

void player_state_save_checkpoint(PlayerState *player,
                                  uint8_t room_x,
                                  uint8_t room_y,
                                  uint8_t hearts_max,
                                  uint8_t oil_max,
                                  uint8_t pulse_duration) {
    player->hearts = hearts_max;
    player->oil = oil_max;
    player->checkpoint.room_x = room_x;
    player->checkpoint.room_y = room_y;
    player->checkpoint.player_x = player->x;
    player->checkpoint.player_y = player->y;
    player->darkness_tick = 0U;
    player->pulse_timer = pulse_duration;
}

void player_state_respawn(PlayerState *player,
                          uint8_t *room_x,
                          uint8_t *room_y,
                          uint8_t respawn_hearts,
                          uint8_t respawn_oil,
                          uint8_t mode_wide) {
    *room_x = player->checkpoint.room_x;
    *room_y = player->checkpoint.room_y;
    player->x = player->checkpoint.player_x;
    player->y = player->checkpoint.player_y;
    player->hearts = respawn_hearts;
    player->oil = respawn_oil;
    player->mode = mode_wide;
    player->pulse_timer = 0U;
    player->pulse_cooldown = 0U;
    player->darkness_tick = 0U;
    player->oil_drain_tick = 0U;
    player->hit_cooldown = 0U;
}
