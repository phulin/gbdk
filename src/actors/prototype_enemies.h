#ifndef ACTORS_PROTOTYPE_ENEMIES_H
#define ACTORS_PROTOTYPE_ENEMIES_H

#include <stdint.h>

#include "../world/prototype_world.h"

typedef uint8_t (*PrototypeLightAtFn)(uint8_t tx, uint8_t ty);

typedef struct PrototypeEnemySystem {
    uint8_t enemy_x[PROTOTYPE_ENEMY_COUNT];
    uint8_t enemy_y[PROTOTYPE_ENEMY_COUNT];
    uint8_t enemy_active[PROTOTYPE_ENEMY_COUNT];
    uint8_t enemy_anim_tick[PROTOTYPE_ENEMY_COUNT];
    uint8_t enemy_anim_frame[PROTOTYPE_ENEMY_COUNT];
    uint8_t drop_x[PROTOTYPE_DROP_COUNT];
    uint8_t drop_y[PROTOTYPE_DROP_COUNT];
    uint8_t drop_active[PROTOTYPE_DROP_COUNT];
} PrototypeEnemySystem;

void prototype_enemy_reset_room(PrototypeEnemySystem *system, uint8_t room_index);
void prototype_enemy_update_ai(PrototypeEnemySystem *system,
                               uint8_t player_x,
                               uint8_t player_y,
                               uint8_t player_tx,
                               uint8_t player_ty,
                               uint8_t room_index,
                               uint8_t switch_active,
                               PrototypeLightAtFn light_at_fn);
void prototype_enemy_apply_pulse(PrototypeEnemySystem *system,
                                 uint8_t player_tx,
                                 uint8_t player_ty);
uint8_t prototype_enemy_collect_drops(PrototypeEnemySystem *system,
                                      uint8_t player_x,
                                      uint8_t player_y,
                                      uint8_t oil_drop_value,
                                      uint8_t current_oil,
                                      uint8_t max_oil);
uint8_t prototype_enemy_hits_player(const PrototypeEnemySystem *system,
                                    uint8_t player_x,
                                    uint8_t player_y);

uint8_t prototype_enemy_is_active(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_enemy_x_at(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_enemy_y_at(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_enemy_anim_frame_at(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_drop_is_active(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_drop_x_at(const PrototypeEnemySystem *system, uint8_t index);
uint8_t prototype_drop_y_at(const PrototypeEnemySystem *system, uint8_t index);

#endif
