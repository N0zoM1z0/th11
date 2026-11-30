#include "RuntimeSoundLoading.hpp"
#include "MusicStream.hpp"
#include "ResourceFile.hpp"

void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);

extern "C" int __stdcall RuntimeSoundLoadingProbe(SoundManagerQueueView *sound, HWND window,
    unsigned char *data, unsigned int bytes, const char *name, unsigned int *chunkBytes, int index,
    SoundDeviceOwnerView *device, int fromDisk)
{
    int result = StartRuntimeSoundLoading(window);
    StartRuntimeSoundReadThread();
    RuntimeSoundReadThread();
    result += InitializeRuntimeSoundDevice(sound, window);
    result += LoadRuntimeSoundBuffer(sound, index, name);
    result += FindRuntimeWaveChunk(data, bytes, name, chunkBytes) != 0;
    RuntimeSoundLoadingThread();
    result += ReleaseRuntimeSoundDevice();
    ClosePreparedMusic(sound);
    result += LoadResourceFile(name, chunkBytes, fromDisk) != 0;
    return result + ConfigurePrimarySoundFormat(device);
}
