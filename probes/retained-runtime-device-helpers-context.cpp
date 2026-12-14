#include "RuntimeSoundInitialization.hpp"
#include "MusicStream.hpp"
#include "ErrorLog.hpp"
int __cdecl InitializeRetainedDirect3DInterface();
int __stdcall PlayRetainedPreparedMusic(SoundManagerQueueView *, int);

extern "C" int __stdcall RetainedRuntimeDeviceHelpersProbe(SoundManagerQueueView *sound,
    int value, ErrorLogBufferView *log, const char *message, MusicControllerView *music, int operation)
{
    switch (operation)
    {
    case 0: return InitializeRetainedDirect3DInterface();
    case 1: return PlayRetainedPreparedMusic(sound, value);
    case 2: return AppendErrorLog(log, message) != 0;
    case 3: return PlayMusicStream(music);
    }
    return 0;
}
