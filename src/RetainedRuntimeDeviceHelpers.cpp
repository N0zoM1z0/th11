#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include "RuntimeSoundInitialization.hpp"
#include "MusicStream.hpp"
#include <d3d9.h>

extern const char g_RuntimeApplicationD3dUnavailable[];

int __cdecl InitializeRetainedDirect3DInterface()
{
    g_MainRuntime.d3dInterface = Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_MainRuntime.d3dInterface)
    {
        AppendErrorLog(&g_RuntimeLog, g_RuntimeApplicationD3dUnavailable);
        return 1;
    }
    return 0;
}

// This independent entry starts the prepared controller, and only publishes
// the playback value when PlayMusicStream succeeds.
int __stdcall PlayRetainedPreparedMusic(SoundManagerQueueView *self, int value)
{
    RuntimeSoundOwnerView *sound = static_cast<RuntimeSoundOwnerView *>(self);
    if (!sound->music) return -1;
    if (FAILED(PlayMusicStream(sound->music))) return -1;
    *reinterpret_cast<int *>(sound->unknown5210) = value;
    return 0;
}
