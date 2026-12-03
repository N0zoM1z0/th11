#include "MainRuntime.hpp"
#include <string.h>

namespace
{
struct RuntimeDefaultPrefix
{
    MainRuntimeView runtime;
    unsigned char tail[0x9c4 - sizeof(MainRuntimeView)];
};
}

// 0x42B9F0: clear the runtime startup prefix and enable the default flags.
MainRuntimeView *__cdecl ResetRuntimeDefaults()
{
    RuntimeDefaultPrefix &state = *reinterpret_cast<RuntimeDefaultPrefix *>(&g_MainRuntime);
    memset(&state, 0, sizeof(state));
    state.runtime.flags |= 0x40;
    state.runtime.flags |= 0x200;
    state.runtime.flags |= 0x4000;
    return &state.runtime;
}
