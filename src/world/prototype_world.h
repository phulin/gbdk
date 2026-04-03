#ifndef WORLD_PROTOTYPE_WORLD_H
#define WORLD_PROTOTYPE_WORLD_H

#include <stdint.h>

#define WORLD_ROOM_WIDTH      2
#define WORLD_ROOM_HEIGHT     2
#define PROTOTYPE_ENEMY_COUNT 2
#define PROTOTYPE_DROP_COUNT  2
#define PROTOTYPE_TRIGGER_NONE 0
#define PROTOTYPE_TRIGGER_SWITCH 1
#define PROTOTYPE_TRIGGER_TIMER_SWITCH 2

uint8_t prototype_room_index(uint8_t room_x, uint8_t room_y);
uint8_t prototype_room_tile(uint8_t room_index, uint8_t tx, uint8_t ty);
uint8_t prototype_room_is_walkable(uint8_t room_index,
                                   uint8_t tx,
                                   uint8_t ty,
                                   uint8_t switch_active);
uint8_t prototype_body_can_move(uint8_t room_index,
                                uint8_t px,
                                uint8_t py,
                                uint8_t switch_active);
uint8_t prototype_room_pulse_trigger(uint8_t room_index,
                                     uint8_t player_tx,
                                     uint8_t player_ty);
uint8_t prototype_room_brazier_nearby(uint8_t room_index,
                                      uint8_t player_tx,
                                      uint8_t player_ty);
uint8_t prototype_enemy_spawn_active(uint8_t room_index, uint8_t enemy_index);
uint8_t prototype_enemy_spawn_x(uint8_t room_index, uint8_t enemy_index);
uint8_t prototype_enemy_spawn_y(uint8_t room_index, uint8_t enemy_index);

#endif
