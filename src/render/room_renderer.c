#include "room_renderer.h"

#include "../tiles.h"

void room_render_state_reset(RoomRenderState *state) {
    state->last_room = 0xFFU;
    state->last_tx = 0xFFU;
    state->last_ty = 0xFFU;
    state->last_mode = 0xFFU;
    state->last_facing = 0xFFU;
    state->last_range = 0xFFU;
    state->last_pulse = 0xFFU;
    state->last_switch = 0xFFU;
}

uint8_t room_render_needs_refresh(const RoomRenderState *state,
                                  const RoomRenderSnapshot *snapshot,
                                  uint8_t force) {
    return force ||
           snapshot->room_index != state->last_room ||
           snapshot->player_tx != state->last_tx ||
           snapshot->player_ty != state->last_ty ||
           snapshot->player_mode != state->last_mode ||
           snapshot->player_facing != state->last_facing ||
           snapshot->light_range != state->last_range ||
           snapshot->pulse_active != state->last_pulse ||
           snapshot->switch_active != state->last_switch;
}

void room_render_record(RoomRenderState *state,
                        const RoomRenderSnapshot *snapshot) {
    state->last_room = snapshot->room_index;
    state->last_tx = snapshot->player_tx;
    state->last_ty = snapshot->player_ty;
    state->last_mode = snapshot->player_mode;
    state->last_facing = snapshot->player_facing;
    state->last_range = snapshot->light_range;
    state->last_pulse = snapshot->pulse_active;
    state->last_switch = snapshot->switch_active;
}

uint8_t room_render_display_tile(uint8_t logic_tile,
                                 uint8_t light_level,
                                 uint8_t switch_active) {
    switch (logic_tile) {
        case LOGIC_WALL:
            if (light_level >= 2U) return TILE_WALL_LIT;
            if (light_level == 1U) return TILE_WALL_DIM;
            return TILE_WALL_DARK;
        case LOGIC_WALL_TOP:
            if (light_level >= 2U) return TILE_WALL_TOP_LIT;
            if (light_level == 1U) return TILE_WALL_TOP_DIM;
            return TILE_WALL_TOP_DARK;
        case LOGIC_BRAZIER:
            if (light_level >= 2U) return TILE_BRAZIER_LIT;
            if (light_level == 1U) return TILE_BRAZIER_DIM;
            return TILE_BRAZIER_DARK;
        case LOGIC_SWITCH:
        case LOGIC_TIMER_SWITCH:
            if (switch_active) {
                if (light_level >= 2U) return TILE_SWITCH_ON_LIT;
                if (light_level == 1U) return TILE_SWITCH_ON_DIM;
                return TILE_SWITCH_ON_DARK;
            }
            if (light_level >= 2U) return TILE_SWITCH_OFF_LIT;
            if (light_level == 1U) return TILE_SWITCH_OFF_DIM;
            return TILE_SWITCH_OFF_DARK;
        case LOGIC_GATE:
            if (switch_active) {
                if (light_level >= 2U) return TILE_GATE_OPEN_LIT;
                if (light_level == 1U) return TILE_GATE_OPEN_DIM;
                return TILE_GATE_OPEN_DARK;
            }
            if (light_level >= 2U) return TILE_GATE_CLOSED_LIT;
            if (light_level == 1U) return TILE_GATE_CLOSED_DIM;
            return TILE_GATE_CLOSED_DARK;
        default:
            if (light_level >= 2U) return TILE_FLOOR_LIT;
            if (light_level == 1U) return TILE_FLOOR_DIM;
            return TILE_FLOOR_DARK;
    }
}
