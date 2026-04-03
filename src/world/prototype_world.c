#include "prototype_world.h"

#include <stdint.h>

#include "../tiles.h"

#define ROOM_COUNT 4

static uint8_t abs_diff_u8(uint8_t a, uint8_t b) {
    return (a > b) ? (a - b) : (b - a);
}

static uint8_t tile_distance(uint8_t ax, uint8_t ay, uint8_t bx, uint8_t by) {
    uint8_t dx = abs_diff_u8(ax, bx);
    uint8_t dy = abs_diff_u8(ay, by);
    return (dx > dy) ? dx : dy;
}

static const uint8_t enemy_spawn_active[ROOM_COUNT][PROTOTYPE_ENEMY_COUNT] = {
    {1, 0},
    {1, 1},
    {1, 0},
    {1, 1}
};

static const uint8_t enemy_spawn_x[ROOM_COUNT][PROTOTYPE_ENEMY_COUNT] = {
    {112, 0},
    {32, 112},
    {136, 0},
    {24, 120}
};

static const uint8_t enemy_spawn_y[ROOM_COUNT][PROTOTYPE_ENEMY_COUNT] = {
    {48, 0},
    {88, 40},
    {24, 0},
    {24, 96}
};

static const uint8_t room_maps[ROOM_COUNT][ROOM_TILE_HEIGHT][ROOM_TILE_WIDTH] = {
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,2,2,0,0,0,0,2,2,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,2,2,0,0,0,0,0,0,0,0,2,2,0,0,0,1},
        {1,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0,1},
        {1,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0,1},
        {1,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,5,5,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,2,2,2,0,0,1},
        {1,0,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,0,0,1},
        {1,0,1,1,1,0,0,0,0,2,2,0,0,0,1,1,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,2,2,0,0,0,0,2,2,0,0,0,0,0,1},
        {0,0,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,1},
        {0,0,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,2,2,0,0,0,0,0,0,0,0,0,0,2,2,0,0,1},
        {1,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1},
        {1,0,0,1,1,0,0,0,0,2,2,0,0,0,0,1,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,2,2,0,0,0,0,0,0,2,2,0,6,0,0,1},
        {1,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {1,0,0,0,0,2,2,0,0,0,0,0,0,2,2,0,0,0,0,5},
        {1,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,2,2,0,0,0,0,2,2,0,0,0,0,2,2,0,0,1},
        {1,0,0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,0,1},
        {1,0,0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,2,2,2,0,0,0,0,2,2,2,0,0,0,0,1},
        {1,0,0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0,0,1},
        {1,0,0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,1},
        {1,0,0,2,2,0,0,0,0,1,1,0,0,0,0,2,2,0,0,1},
        {0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0},
        {0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0},
        {1,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,2,2,0,1,1,0,0,2,2,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,0,0,0,0,0,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,1},
        {1,0,0,0,2,2,0,0,0,0,0,0,0,0,2,2,0,0,0,1},
        {1,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    }
};

uint8_t prototype_room_index(uint8_t room_x, uint8_t room_y) {
    return (room_y * WORLD_ROOM_WIDTH) + room_x;
}

uint8_t prototype_room_tile(uint8_t room_index, uint8_t tx, uint8_t ty) {
    return room_maps[room_index][ty][tx];
}

uint8_t prototype_room_is_walkable(uint8_t room_index,
                                   uint8_t tx,
                                   uint8_t ty,
                                   uint8_t switch_active) {
    uint8_t tile;

    if (tx >= ROOM_TILE_WIDTH || ty >= ROOM_TILE_HEIGHT) {
        return 0U;
    }

    tile = prototype_room_tile(room_index, tx, ty);
    if (tile == LOGIC_FLOOR || tile == LOGIC_SWITCH || tile == LOGIC_TIMER_SWITCH) {
        return 1U;
    }

    if (tile == LOGIC_GATE && switch_active) {
        return 1U;
    }

    return 0U;
}

uint8_t prototype_body_can_move(uint8_t room_index,
                                uint8_t px,
                                uint8_t py,
                                uint8_t switch_active) {
    uint8_t left = px + 2U;
    uint8_t right = px + 13U;
    uint8_t top = py + 4U;
    uint8_t bottom = py + 15U;

    return prototype_room_is_walkable(room_index, left >> 3, top >> 3, switch_active) &&
           prototype_room_is_walkable(room_index, right >> 3, top >> 3, switch_active) &&
           prototype_room_is_walkable(room_index, left >> 3, bottom >> 3, switch_active) &&
           prototype_room_is_walkable(room_index, right >> 3, bottom >> 3, switch_active);
}

uint8_t prototype_room_pulse_trigger(uint8_t room_index,
                                     uint8_t player_tx,
                                     uint8_t player_ty) {
    uint8_t x;
    uint8_t y;

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            uint8_t tile = prototype_room_tile(room_index, x, y);

            if (tile_distance(x, y, player_tx, player_ty) > 3U) {
                continue;
            }

            if (tile == LOGIC_SWITCH) {
                return PROTOTYPE_TRIGGER_SWITCH;
            }

            if (tile == LOGIC_TIMER_SWITCH) {
                return PROTOTYPE_TRIGGER_TIMER_SWITCH;
            }
        }
    }

    return PROTOTYPE_TRIGGER_NONE;
}

uint8_t prototype_room_brazier_nearby(uint8_t room_index,
                                      uint8_t player_tx,
                                      uint8_t player_ty) {
    uint8_t x;
    uint8_t y;

    for (y = 0; y < ROOM_TILE_HEIGHT; y++) {
        for (x = 0; x < ROOM_TILE_WIDTH; x++) {
            if (prototype_room_tile(room_index, x, y) == LOGIC_BRAZIER) {
                uint8_t dx = abs_diff_u8(player_tx, x);
                uint8_t dy = abs_diff_u8(player_ty, y);
                if ((dx + dy) <= 1U) {
                    return 1U;
                }
            }
        }
    }

    return 0U;
}

uint8_t prototype_enemy_spawn_active(uint8_t room_index, uint8_t enemy_index) {
    return enemy_spawn_active[room_index][enemy_index];
}

uint8_t prototype_enemy_spawn_x(uint8_t room_index, uint8_t enemy_index) {
    return enemy_spawn_x[room_index][enemy_index];
}

uint8_t prototype_enemy_spawn_y(uint8_t room_index, uint8_t enemy_index) {
    return enemy_spawn_y[room_index][enemy_index];
}
