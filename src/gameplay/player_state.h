#ifndef GAMEPLAY_PLAYER_STATE_H
#define GAMEPLAY_PLAYER_STATE_H

#include <stdint.h>

typedef struct PlayerCheckpoint {
    uint8_t room_x;
    uint8_t room_y;
    uint8_t player_x;
    uint8_t player_y;
} PlayerCheckpoint;

typedef struct PlayerState {
    uint8_t x;
    uint8_t y;
    uint8_t hearts;
    uint8_t oil;
    uint8_t mode;
    uint8_t facing;
    uint8_t walk_frame;
    uint8_t walk_tick;
    uint8_t pulse_timer;
    uint8_t pulse_cooldown;
    uint8_t oil_drain_tick;
    uint8_t darkness_tick;
    uint8_t hit_cooldown;
    PlayerCheckpoint checkpoint;
} PlayerState;

void player_state_init(PlayerState *player,
                       uint8_t start_x,
                       uint8_t start_y,
                       uint8_t hearts_max,
                       uint8_t oil_max,
                       uint8_t mode,
                       uint8_t facing);
uint8_t player_state_center_tx(const PlayerState *player);
uint8_t player_state_center_ty(const PlayerState *player);
void player_state_update_animation(PlayerState *player, uint8_t moved);
void player_state_toggle_mode(PlayerState *player);
void player_state_save_checkpoint(PlayerState *player,
                                  uint8_t room_x,
                                  uint8_t room_y,
                                  uint8_t hearts_max,
                                  uint8_t oil_max,
                                  uint8_t pulse_duration);
void player_state_respawn(PlayerState *player,
                          uint8_t *room_x,
                          uint8_t *room_y,
                          uint8_t respawn_hearts,
                          uint8_t respawn_oil,
                          uint8_t mode_wide);

#endif
