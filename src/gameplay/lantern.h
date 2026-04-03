#ifndef GAMEPLAY_LANTERN_H
#define GAMEPLAY_LANTERN_H

#include <stdint.h>

#define MODE_WIDE   0
#define MODE_NARROW 1

#define FACE_DOWN   0
#define FACE_UP     1
#define FACE_LEFT   2
#define FACE_RIGHT  3

uint8_t lantern_light_range(uint8_t oil, uint8_t mode);
uint8_t lantern_light_level_at(uint8_t tx, uint8_t ty,
                               uint8_t center_tx, uint8_t center_ty,
                               uint8_t oil, uint8_t mode, uint8_t facing);
uint8_t lantern_pulse_light_level_at(uint8_t tx, uint8_t ty,
                                     uint8_t center_tx, uint8_t center_ty,
                                     uint8_t pulse_timer);
uint8_t lantern_drain_limit(uint8_t mode);

#endif
