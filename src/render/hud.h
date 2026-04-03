#ifndef RENDER_HUD_H
#define RENDER_HUD_H

#include <stdint.h>

void hud_build_row(uint8_t *row,
                   uint8_t row_width,
                   uint8_t hearts,
                   uint8_t max_hearts,
                   uint8_t oil,
                   uint8_t mode,
                   uint8_t timer_segments);

#endif
