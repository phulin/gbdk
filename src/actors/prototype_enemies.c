#include "prototype_enemies.h"

#define ENEMY_SPEED 1
#define ENEMY_CHASE_RANGE 6

static uint8_t abs_diff_u8(uint8_t a, uint8_t b) {
    return (a > b) ? (a - b) : (b - a);
}

static uint8_t tile_distance(uint8_t ax, uint8_t ay, uint8_t bx, uint8_t by) {
    uint8_t dx = abs_diff_u8(ax, bx);
    uint8_t dy = abs_diff_u8(ay, by);
    return (dx > dy) ? dx : dy;
}

static void prototype_enemy_spawn_drop(PrototypeEnemySystem *system, uint8_t px, uint8_t py) {
    uint8_t i;

    for (i = 0; i < PROTOTYPE_DROP_COUNT; i++) {
        if (!system->drop_active[i]) {
            system->drop_active[i] = 1U;
            system->drop_x[i] = px;
            system->drop_y[i] = py;
            return;
        }
    }
}

static uint8_t prototype_enemy_can_move_to(const PrototypeEnemySystem *system,
                                           uint8_t enemy_index,
                                           uint8_t new_x,
                                           uint8_t new_y,
                                           uint8_t room_index,
                                           uint8_t switch_active) {
    uint8_t i;
    uint8_t dx;
    uint8_t dy;

    if (!prototype_room_is_walkable(room_index,
                                    (new_x + 4U) >> 3,
                                    (new_y + 4U) >> 3,
                                    switch_active)) {
        return 0U;
    }

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        if (i != enemy_index && system->enemy_active[i]) {
            dx = abs_diff_u8(new_x, system->enemy_x[i]);
            dy = abs_diff_u8(new_y, system->enemy_y[i]);
            if (dx < 8U && dy < 8U) {
                return 0U;
            }
        }
    }

    return 1U;
}

static void prototype_enemy_move_axis(PrototypeEnemySystem *system,
                                      uint8_t enemy_index,
                                      int8_t step_x,
                                      int8_t step_y,
                                      uint8_t room_index,
                                      uint8_t switch_active) {
    uint8_t next_x = system->enemy_x[enemy_index];
    uint8_t next_y = system->enemy_y[enemy_index];

    if (step_x < 0 && next_x > 0U) next_x--;
    if (step_x > 0 && next_x < 144U) next_x++;
    if (step_y < 0 && next_y > 0U) next_y--;
    if (step_y > 0 && next_y < 120U) next_y++;

    if ((step_x != 0) &&
        prototype_enemy_can_move_to(system, enemy_index, next_x, system->enemy_y[enemy_index], room_index, switch_active)) {
        system->enemy_x[enemy_index] = next_x;
    }
    if ((step_y != 0) &&
        prototype_enemy_can_move_to(system, enemy_index, system->enemy_x[enemy_index], next_y, room_index, switch_active)) {
        system->enemy_y[enemy_index] = next_y;
    }
}

void prototype_enemy_reset_room(PrototypeEnemySystem *system, uint8_t room_index) {
    uint8_t i;

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        system->enemy_active[i] = prototype_enemy_spawn_active(room_index, i);
        system->enemy_x[i] = prototype_enemy_spawn_x(room_index, i);
        system->enemy_y[i] = prototype_enemy_spawn_y(room_index, i);
        system->enemy_anim_tick[i] = 0U;
        system->enemy_anim_frame[i] = 0U;
        system->drop_active[i] = 0U;
        system->drop_x[i] = 0U;
        system->drop_y[i] = 0U;
    }
}

void prototype_enemy_update_ai(PrototypeEnemySystem *system,
                               uint8_t player_x,
                               uint8_t player_y,
                               uint8_t player_tx,
                               uint8_t player_ty,
                               uint8_t room_index,
                               uint8_t switch_active,
                               PrototypeLightAtFn light_at_fn) {
    uint8_t i;

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        uint8_t enemy_tx;
        uint8_t enemy_ty;
        uint8_t light;
        uint8_t dist;
        int8_t step_x = 0;
        int8_t step_y = 0;

        if (!system->enemy_active[i]) {
            continue;
        }

        enemy_tx = (system->enemy_x[i] + 4U) >> 3;
        enemy_ty = (system->enemy_y[i] + 4U) >> 3;
        light = light_at_fn(enemy_tx, enemy_ty);
        dist = tile_distance(enemy_tx, enemy_ty, player_tx, player_ty);

        if (light >= 2U) {
            if (system->enemy_x[i] < player_x) step_x = -ENEMY_SPEED;
            else if (system->enemy_x[i] > player_x) step_x = ENEMY_SPEED;

            if (system->enemy_y[i] < player_y) step_y = -ENEMY_SPEED;
            else if (system->enemy_y[i] > player_y) step_y = ENEMY_SPEED;
        } else if (dist <= ENEMY_CHASE_RANGE) {
            if (system->enemy_x[i] < player_x) step_x = ENEMY_SPEED;
            else if (system->enemy_x[i] > player_x) step_x = -ENEMY_SPEED;

            if (system->enemy_y[i] < player_y) step_y = ENEMY_SPEED;
            else if (system->enemy_y[i] > player_y) step_y = -ENEMY_SPEED;
        }

        prototype_enemy_move_axis(system, i, step_x, step_y, room_index, switch_active);

        system->enemy_anim_tick[i]++;
        if (system->enemy_anim_tick[i] >= 12U) {
            system->enemy_anim_tick[i] = 0U;
            system->enemy_anim_frame[i] ^= 1U;
        }
    }
}

void prototype_enemy_apply_pulse(PrototypeEnemySystem *system,
                                 uint8_t player_tx,
                                 uint8_t player_ty) {
    uint8_t i;

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        uint8_t enemy_tx;
        uint8_t enemy_ty;

        if (!system->enemy_active[i]) {
            continue;
        }

        enemy_tx = (system->enemy_x[i] + 4U) >> 3;
        enemy_ty = (system->enemy_y[i] + 4U) >> 3;

        if (tile_distance(enemy_tx, enemy_ty, player_tx, player_ty) <= 3U) {
            prototype_enemy_spawn_drop(system, system->enemy_x[i], system->enemy_y[i]);
            system->enemy_active[i] = 0U;
        }
    }
}

uint8_t prototype_enemy_collect_drops(PrototypeEnemySystem *system,
                                      uint8_t player_x,
                                      uint8_t player_y,
                                      uint8_t oil_drop_value,
                                      uint8_t current_oil,
                                      uint8_t max_oil) {
    uint8_t i;
    uint8_t oil = current_oil;

    for (i = 0; i < PROTOTYPE_DROP_COUNT; i++) {
        uint8_t dx;
        uint8_t dy;

        if (!system->drop_active[i]) {
            continue;
        }

        dx = abs_diff_u8(player_x, system->drop_x[i]);
        dy = abs_diff_u8(player_y, system->drop_y[i]);

        if (dx < 12U && dy < 12U) {
            system->drop_active[i] = 0U;
            if (oil <= (max_oil - oil_drop_value)) {
                oil += oil_drop_value;
            } else {
                oil = max_oil;
            }
        }
    }

    return oil;
}

uint8_t prototype_enemy_hits_player(const PrototypeEnemySystem *system,
                                    uint8_t player_x,
                                    uint8_t player_y) {
    uint8_t i;

    for (i = 0; i < PROTOTYPE_ENEMY_COUNT; i++) {
        uint8_t dx;
        uint8_t dy;

        if (!system->enemy_active[i]) {
            continue;
        }

        dx = abs_diff_u8(player_x, system->enemy_x[i]);
        dy = abs_diff_u8(player_y, system->enemy_y[i]);

        if (dx < 12U && dy < 12U) {
            return 1U;
        }
    }

    return 0U;
}

uint8_t prototype_enemy_is_active(const PrototypeEnemySystem *system, uint8_t index) {
    return system->enemy_active[index];
}

uint8_t prototype_enemy_x_at(const PrototypeEnemySystem *system, uint8_t index) {
    return system->enemy_x[index];
}

uint8_t prototype_enemy_y_at(const PrototypeEnemySystem *system, uint8_t index) {
    return system->enemy_y[index];
}

uint8_t prototype_enemy_anim_frame_at(const PrototypeEnemySystem *system, uint8_t index) {
    return system->enemy_anim_frame[index];
}

uint8_t prototype_drop_is_active(const PrototypeEnemySystem *system, uint8_t index) {
    return system->drop_active[index];
}

uint8_t prototype_drop_x_at(const PrototypeEnemySystem *system, uint8_t index) {
    return system->drop_x[index];
}

uint8_t prototype_drop_y_at(const PrototypeEnemySystem *system, uint8_t index) {
    return system->drop_y[index];
}
