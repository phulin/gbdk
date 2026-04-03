#include "player_sprites.h"

#include <gb/gb.h>

#include "../sprites.h"
#include "../gameplay/lantern.h"

uint8_t player_sprite_frame_base(uint8_t facing, uint8_t walk_frame) {
    switch (facing) {
        case FACE_UP:
            return (walk_frame == 0U) ? (WREN_FRAME_UP_IDLE * PLAYER_FRAME_TILE_COUNT)
                                      : (WREN_FRAME_UP_WALK * PLAYER_FRAME_TILE_COUNT);
        case FACE_LEFT:
            return (walk_frame == 0U) ? (WREN_FRAME_LEFT_IDLE * PLAYER_FRAME_TILE_COUNT)
                                      : (WREN_FRAME_LEFT_WALK * PLAYER_FRAME_TILE_COUNT);
        case FACE_RIGHT:
            return (walk_frame == 0U) ? (WREN_FRAME_RIGHT_IDLE * PLAYER_FRAME_TILE_COUNT)
                                      : (WREN_FRAME_RIGHT_WALK * PLAYER_FRAME_TILE_COUNT);
        default:
            return (walk_frame == 0U) ? (WREN_FRAME_DOWN_IDLE * PLAYER_FRAME_TILE_COUNT)
                                      : (WREN_FRAME_DOWN_WALK * PLAYER_FRAME_TILE_COUNT);
    }
}

void player_sprite_apply_tiles(uint8_t sprite_base_tile) {
    set_sprite_tile(0, sprite_base_tile);
    set_sprite_tile(1, sprite_base_tile + 1U);
    set_sprite_tile(2, sprite_base_tile + 2U);
    set_sprite_tile(3, sprite_base_tile + 3U);
}

void player_sprite_move(uint8_t player_x,
                        uint8_t player_y,
                        uint8_t sprite_offset_x,
                        uint8_t sprite_offset_y,
                        uint8_t playfield_offset_y) {
    uint8_t sx = player_x + sprite_offset_x;
    uint8_t sy = player_y + sprite_offset_y + playfield_offset_y;

    move_sprite(0, sx, sy);
    move_sprite(1, sx + 8U, sy);
    move_sprite(2, sx, sy + 8U);
    move_sprite(3, sx + 8U, sy + 8U);
}

void player_pulse_move(uint8_t pulse_timer,
                       uint8_t player_x,
                       uint8_t player_y,
                       uint8_t sprite_offset_x,
                       uint8_t sprite_offset_y,
                       uint8_t playfield_offset_y) {
    uint8_t center_x = player_x + sprite_offset_x + 8U;
    uint8_t center_y = player_y + sprite_offset_y + playfield_offset_y + 8U;

    if (pulse_timer == 0U) {
        move_sprite(4, 0, 0);
        move_sprite(5, 0, 0);
        move_sprite(6, 0, 0);
        move_sprite(7, 0, 0);
        return;
    }

    move_sprite(4, center_x, center_y - 16U);
    move_sprite(5, center_x, center_y + 8U);
    move_sprite(6, center_x - 12U, center_y - 4U);
    move_sprite(7, center_x + 12U, center_y - 4U);
}
