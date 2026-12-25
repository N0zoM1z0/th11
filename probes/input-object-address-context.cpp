// Native 0x4C92A8 starts one input object: its address is loaded into ECX at
// 0x40D64E, 0x436080 and 0x457A00, and the saved joystick bindings at 0x4C93DC
// lie inside it, so VC9 must assume pointer stores can reach them. The
// reconstruction names the fields as separate globals; this link context only
// exposes their address the way the native object's address is exposed. It
// contains no game logic and is not part of any exact owner.
#include "InputBackend.hpp"

const void *g_InputObjectFields[1];

extern "C" __declspec(dllexport) void __stdcall ExposeInputObjectFields()
{
    g_InputObjectFields[0] = &g_JoystickBindings;
}
