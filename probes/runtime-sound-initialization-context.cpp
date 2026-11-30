#include "RuntimeSoundInitialization.hpp"
#include "MusicStream.hpp"

void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);

extern "C" int __stdcall RuntimeSoundInitializationProbe(SoundManagerQueueView *sound,
    SoundDeviceOwnerView *device, MusicControllerView **music, GUID algorithm,
    DWORD bytes, HANDLE event, SoundTrackRecord *record)
{
    int result = InitializeRuntimeSoundEffects(sound);
    result += PrepareRuntimeMusicArchive(sound) + StopRuntimeSoundThreads();
    ClosePreparedMusic(sound);
    return result + device->CreateFileMusicStream(music, algorithm, bytes, event, record);
}
