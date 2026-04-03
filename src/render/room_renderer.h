#ifndef RENDER_ROOM_RENDERER_H
#define RENDER_ROOM_RENDERER_H

#include <stdint.h>

typedef struct RoomRenderSnapshot {
    uint8_t room_index;
    uint8_t player_tx;
    uint8_t player_ty;
    uint8_t player_mode;
    uint8_t player_facing;
    uint8_t light_range;
    uint8_t pulse_active;
    uint8_t switch_active;
} RoomRenderSnapshot;

typedef struct RoomRenderState {
    uint8_t last_room;
    uint8_t last_tx;
    uint8_t last_ty;
    uint8_t last_mode;
    uint8_t last_facing;
    uint8_t last_range;
    uint8_t last_pulse;
    uint8_t last_switch;
} RoomRenderState;

void room_render_state_reset(RoomRenderState *state);
uint8_t room_render_needs_refresh(const RoomRenderState *state,
                                  const RoomRenderSnapshot *snapshot,
                                  uint8_t force);
void room_render_record(RoomRenderState *state,
                        const RoomRenderSnapshot *snapshot);
uint8_t room_render_display_tile(uint8_t logic_tile,
                                 uint8_t light_level,
                                 uint8_t switch_active);

#endif
