#include "InputBackend.hpp"

// 0x457A30 publishes an already-combined mask for one input slot.
unsigned int __stdcall PublishInputForSlot(unsigned int slot, unsigned int buttons)
{
    slot *= 0x148u;
    InputStateView *state = reinterpret_cast<InputStateView *>(
        reinterpret_cast<unsigned char *>(&g_InputState) + slot);
    state->previous = state->current;
    state->current = buttons;
    UpdateInputRepeatState(state);
    return buttons;
}
