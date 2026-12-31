#include "InputBackend.hpp"
#include "InputBindingDefaults.hpp"
#include <stddef.h>

namespace
{
struct InputBindingSlotView
{
    unsigned char state[0x134];
    short bindings[9];
    unsigned char reserved146[2];
};
typedef char InputBindingOffset[(offsetof(InputBindingSlotView, bindings) == 0x134) ? 1 : -1];
typedef char InputBindingStride[(sizeof(InputBindingSlotView) == 0x148) ? 1 : -1];
}

// The CRT callback initializes the binding tail of each of the three slots.
void __cdecl InitializeInputBindingSlots()
{
    InputBindingSlotView *slots = reinterpret_cast<InputBindingSlotView *>(&g_InputState);
    SetDefaultInputBindings(slots[0].bindings);
    SetDefaultInputBindings(slots[1].bindings);
    SetDefaultInputBindings(slots[2].bindings);
}
