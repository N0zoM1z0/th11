#pragma once
#include "RuntimeSoundInitialization.hpp"

unsigned char *__stdcall FindRuntimeWaveChunk(unsigned char *data, unsigned int bytes,
    const char *name, unsigned int *chunkBytes);
int __stdcall LoadRuntimeSoundBuffer(SoundManagerQueueView *self, int index, const char *filename);
int __stdcall InitializeRuntimeSoundDevice(SoundManagerQueueView *self, HWND window);
void __cdecl RuntimeSoundLoadingThread();
int __cdecl ReleaseRuntimeSoundDevice();
int __stdcall StartRuntimeSoundLoading(HWND window);
void __cdecl RuntimeSoundReadThread();
void __cdecl StartRuntimeSoundReadThread();
int __cdecl CancelRuntimeSoundLoading();
int __stdcall PreloadRuntimeSoundBuffer(SoundManagerQueueView *self, int index, const char *filename);
int __stdcall LoadRuntimeSoundFormats(SoundManagerQueueView *self);
