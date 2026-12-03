#include "MainRuntime.hpp"
#include "RuntimeInputInitialization.hpp"
#include "AsciiLifecycle.hpp"

// 0x428FC0: suspend the ASCII update, draw, and overlay chain entries.
void __cdecl PauseFrontAsciiChains()
{
    AsciiManagerObject *ascii = g_AsciiManager;
    ascii->updateChain->flags |= 2;
    ascii->drawChain->flags |= 2;
    ascii->overlayChain->flags |= 2;
}

// 0x428FE0: publish the next runtime mode.
void __stdcall SetFrontRuntimeMode(int mode, MainRuntimeView *self)
{
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(self) + 0x558) = mode;
}

// 0x428FF0: return option bit 4 as an integer 0 or 1.
int __stdcall ReadFrontRuntimeOption4(MainRuntimeView *self)
{
    return (reinterpret_cast<RuntimeInputOwnerView *>(self)->options >> 4) & 1;
}
