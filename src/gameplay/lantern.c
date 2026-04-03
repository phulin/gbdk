#include "lantern.h"

static uint8_t abs_diff_u8(uint8_t a, uint8_t b) {
    return (a > b) ? (a - b) : (b - a);
}

uint8_t lantern_light_range(uint8_t oil, uint8_t mode) {
    if (oil == 0) {
        return 0;
    }

    if (mode == MODE_WIDE) {
        if (oil > 75U) return 4;
        if (oil > 50U) return 3;
        if (oil > 25U) return 2;
        return 1;
    }

    if (oil > 75U) return 6;
    if (oil > 50U) return 5;
    if (oil > 25U) return 4;
    return 3;
}

uint8_t lantern_light_level_at(uint8_t tx, uint8_t ty,
                               uint8_t center_tx, uint8_t center_ty,
                               uint8_t oil, uint8_t mode, uint8_t facing) {
    uint8_t range = lantern_light_range(oil, mode);

    if (range == 0) {
        return 0;
    }

    if (mode == MODE_WIDE) {
        uint8_t dx = abs_diff_u8(tx, center_tx);
        uint8_t dy = abs_diff_u8(ty, center_ty);
        uint8_t dist = (dx > dy) ? dx : dy;

        if (dist > range) return 0;
        if (dist <= 1U) return 3;
        if (dist == 2U) return 2;
        return 1;
    } else {
        uint8_t forward;
        uint8_t side;
        uint8_t max_side;

        switch (facing) {
            case FACE_UP:
                if (ty > center_ty) return 0;
                forward = center_ty - ty;
                side = abs_diff_u8(tx, center_tx);
                break;
            case FACE_DOWN:
                if (ty < center_ty) return 0;
                forward = ty - center_ty;
                side = abs_diff_u8(tx, center_tx);
                break;
            case FACE_LEFT:
                if (tx > center_tx) return 0;
                forward = center_tx - tx;
                side = abs_diff_u8(ty, center_ty);
                break;
            default:
                if (tx < center_tx) return 0;
                forward = tx - center_tx;
                side = abs_diff_u8(ty, center_ty);
                break;
        }

        if (forward > range) return 0;
        max_side = (forward + 1U) >> 1;
        if (side > max_side) return 0;
        if (forward <= 1U) return 3;
        if (forward <= 3U) return 2;
        return 1;
    }
}

uint8_t lantern_pulse_light_level_at(uint8_t tx, uint8_t ty,
                                     uint8_t center_tx, uint8_t center_ty,
                                     uint8_t pulse_timer) {
    uint8_t dx;
    uint8_t dy;
    uint8_t dist;

    if (pulse_timer == 0) {
        return 0;
    }

    dx = abs_diff_u8(tx, center_tx);
    dy = abs_diff_u8(ty, center_ty);
    dist = (dx > dy) ? dx : dy;

    return (dist <= 3U) ? 3U : 0U;
}

uint8_t lantern_drain_limit(uint8_t mode) {
    return (mode == MODE_WIDE) ? 60U : 90U;
}
