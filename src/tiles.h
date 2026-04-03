// Shared tile identifiers and background tile data declarations.
#ifndef TILES_H
#define TILES_H

#include <stdint.h>

#define LOGIC_FLOOR       0
#define LOGIC_WALL        1
#define LOGIC_WALL_TOP    2
#define LOGIC_BRAZIER     3
#define LOGIC_SWITCH      4
#define LOGIC_GATE        5
#define LOGIC_TIMER_SWITCH 6

#define TILE_FLOOR_LIT        0
#define TILE_FLOOR_DIM        1
#define TILE_FLOOR_DARK       2
#define TILE_WALL_LIT         3
#define TILE_WALL_DIM         4
#define TILE_WALL_DARK        5
#define TILE_WALL_TOP_LIT     6
#define TILE_WALL_TOP_DIM     7
#define TILE_WALL_TOP_DARK    8
#define TILE_BRAZIER_LIT      9
#define TILE_BRAZIER_DIM      10
#define TILE_BRAZIER_DARK     11
#define TILE_UI_BLANK         12
#define TILE_UI_HEART         13
#define TILE_UI_EMPTY         14
#define TILE_UI_FULL          15
#define TILE_UI_O             16
#define TILE_UI_I             17
#define TILE_UI_L             18
#define TILE_UI_N             19
#define TILE_UI_W             20
#define TILE_UI_0             21
#define TILE_UI_1             22
#define TILE_UI_2             23
#define TILE_UI_3             24
#define TILE_UI_4             25
#define TILE_UI_5             26
#define TILE_UI_6             27
#define TILE_UI_7             28
#define TILE_UI_8             29
#define TILE_UI_9             30
#define TILE_SWITCH_OFF_LIT   31
#define TILE_SWITCH_OFF_DIM   32
#define TILE_SWITCH_OFF_DARK  33
#define TILE_SWITCH_ON_LIT    34
#define TILE_SWITCH_ON_DIM    35
#define TILE_SWITCH_ON_DARK   36
#define TILE_GATE_CLOSED_LIT  37
#define TILE_GATE_CLOSED_DIM  38
#define TILE_GATE_CLOSED_DARK 39
#define TILE_GATE_OPEN_LIT    40
#define TILE_GATE_OPEN_DIM    41
#define TILE_GATE_OPEN_DARK   42

#define BG_TILE_COUNT     43
#define ROOM_COUNT        4
#define ROOM_TILE_WIDTH   20
#define ROOM_TILE_HEIGHT  17

extern const uint8_t bg_tiles[];

#endif
