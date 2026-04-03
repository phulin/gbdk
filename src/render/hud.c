#include "hud.h"

#include "../gameplay/lantern.h"
#include "../tiles.h"

static uint8_t digit_tile(uint8_t value) {
    return TILE_UI_0 + value;
}

void hud_build_row(uint8_t *row,
                   uint8_t row_width,
                   uint8_t hearts,
                   uint8_t max_hearts,
                   uint8_t oil,
                   uint8_t mode,
                   uint8_t timer_segments) {
    uint8_t i;
    uint8_t oil_segments = (oil + 24U) / 25U;
    uint8_t fill = (timer_segments != 0U) ? timer_segments : oil_segments;

    for (i = 0; i < row_width; i++) {
        row[i] = TILE_UI_BLANK;
    }

    for (i = 0; i < max_hearts; i++) {
        row[i] = (i < hearts) ? TILE_UI_HEART : TILE_UI_EMPTY;
    }

    row[6] = TILE_UI_O;
    row[7] = TILE_UI_I;
    row[8] = TILE_UI_L;
    row[10] = digit_tile(oil / 100U);
    row[11] = digit_tile((oil / 10U) % 10U);
    row[12] = digit_tile(oil % 10U);
    row[14] = (mode == MODE_WIDE) ? TILE_UI_W : TILE_UI_N;

    for (i = 0; i < 4U; i++) {
        row[16 + i] = (i < fill) ? TILE_UI_FULL : TILE_UI_EMPTY;
    }
}
