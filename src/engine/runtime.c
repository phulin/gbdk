#pragma bank 0

#include <gb/gb.h>

#include "game_loop.h"

void main(void) {
    game_init();

    while (1) {
        game_tick();
        vsync();
    }
}
