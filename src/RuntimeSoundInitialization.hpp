#pragma once
#include "SoundQueue.hpp"

// Tail of the same sound manager whose queue view ends at +0x5108.
struct RuntimeSoundOwnerView : SoundManagerQueueView
{
    char archiveName[256];
    MusicControllerView *music;
    HANDLE musicEvent;
    unsigned char unknown5210[8];
    HANDLE effectThread, effectWorker;
    unsigned int unknown5220;
    int stopEffects;
    HWND loadingWindow;
    int loadingFinished;
    unsigned char *loadingSamples[46];
    int musicVolume, effectVolume, effectAttenuation;
};
typedef char RuntimeSoundArchiveOffset[(offsetof(RuntimeSoundOwnerView, archiveName) == 0x5108) ? 1 : -1];
typedef char RuntimeSoundThreadOffset[(offsetof(RuntimeSoundOwnerView, effectThread) == 0x5218) ? 1 : -1];
typedef char RuntimeSoundVolumeOffset[(offsetof(RuntimeSoundOwnerView, musicVolume) == 0x52e8) ? 1 : -1];
typedef char RuntimeSoundSampleOffset[(offsetof(RuntimeSoundOwnerView, loadingSamples) == 0x5230) ? 1 : -1];

extern const char g_RuntimeMusicArchiveName[];
int __cdecl StopRuntimeSoundThreads();
int __stdcall InitializeRuntimeSoundEffects(SoundManagerQueueView *self);
int __stdcall PrepareRuntimeMusicArchive(SoundManagerQueueView *self);
