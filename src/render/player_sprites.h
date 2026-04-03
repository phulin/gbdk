#ifndef RENDER_PLAYER_SPRITES_H
#define RENDER_PLAYER_SPRITES_H

#include <stdint.h>

uint8_t player_sprite_frame_base(uint8_t facing, uint8_t walk_frame);
void player_sprite_apply_tiles(uint8_t sprite_base_tile);
void player_sprite_move(uint8_t player_x,
                        uint8_t player_y,
                        uint8_t sprite_offset_x,
                        uint8_t sprite_offset_y,
                        uint8_t playfield_offset_y);
void player_pulse_move(uint8_t pulse_timer,
                       uint8_t player_x,
                       uint8_t player_y,
                       uint8_t sprite_offset_x,
                       uint8_t sprite_offset_y,
                       uint8_t playfield_offset_y);

#endif
