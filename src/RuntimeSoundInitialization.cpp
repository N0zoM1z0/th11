#include "RuntimeSoundInitialization.hpp"
#include "MusicStream.hpp"
#include "MainRuntime.hpp"
#include <string.h>

void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);
extern const GUID g_PreparedMusicStreamAlgorithm;

struct RuntimeSoundDuplicate
{
    unsigned int index;
    short volume;
    unsigned short unknown006;
};
extern const RuntimeSoundDuplicate g_RuntimeSoundDuplicates[56];

// 0x449050: request shutdown, wait for both workers, and close their handles.
int __cdecl StopRuntimeSoundThreads()
{
    RuntimeSoundOwnerView &sound = *reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    if (sound.effectThread)
    {
        if (!sound.stopEffects) sound.stopEffects = 1;
        while (WaitForSingleObject(sound.effectThread, 100) == WAIT_TIMEOUT)
            Sleep(1);
        while (WaitForSingleObject(sound.effectWorker, 100) == WAIT_TIMEOUT)
            Sleep(1);
        CloseHandle(sound.effectThread);
        CloseHandle(sound.effectWorker);
        sound.effectThread = 0;
        sound.effectWorker = 0;
    }
    return 0;
}

// 0x449B30: initialize file-backed music and its streaming thread.
int __stdcall PrepareRuntimeMusicArchive(SoundManagerQueueView *self)
{
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(self);
    strcpy(sound->archiveName, g_RuntimeMusicArchiveName);
    if (!self->enabled) return -1;
    if (!reinterpret_cast<SoundDeviceOwnerView *>(self)->device) return -1;
    ClosePreparedMusic(self);
    SoundTrackRecord *record = self->records;
    unsigned int align = record->blockAlign;
    unsigned int bytes = record->samplesPerSecond * align;
    bytes += bytes;
    bytes += bytes;
    bytes >>= 4;
    sound->musicEvent = CreateEventA(0, FALSE, FALSE, 0);
    self->thread = CreateThread(0, 0, MusicStreamingThread,
        *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x58),
        0, &self->threadId);
    bytes -= bytes % align;
    HRESULT result = reinterpret_cast<SoundDeviceOwnerView *>(self->enabled)->CreateFileMusicStream(&sound->music,
        g_PreparedMusicStreamAlgorithm, bytes, sound->musicEvent, record);
    return result < 0 ? -1 : 0;
}

// 0x44A0A0: clear effect slots, duplicate the configured buffers, and set gain.
int __stdcall InitializeRuntimeSoundEffects(SoundManagerQueueView *self)
{
    for (int i = 0; i < 12; ++i) self->effects.ids[i] = -1;
    StopRuntimeSoundThreads();
    if (!self->enabled) return -1;
    SoundDeviceView *device = reinterpret_cast<SoundDeviceOwnerView *>(self)->device;
    if (device)
    {
        SoundBufferView **buffers = reinterpret_cast<SoundBufferView **>(
            reinterpret_cast<unsigned char *>(self) + 8);
        SoundBufferView **duplicates = reinterpret_cast<SoundBufferView **>(
            reinterpret_cast<unsigned char *>(self) + 0x208);
        for (unsigned int i = 0; i < 56; ++i)
        {
            reinterpret_cast<SoundDeviceOwnerView *>(self)->device->DuplicateSoundBuffer(
                buffers[g_RuntimeSoundDuplicates[i].index], &duplicates[i]);
            duplicates[i]->SetCurrentPosition(0);
            duplicates[i]->SetVolume(g_RuntimeSoundDuplicates[i].volume);
        }
        RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(self);
        sound->musicVolume = *reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x1e8);
        sound->effectVolume = *reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x1e9);
        if (sound->effectVolume)
        {
            float level = static_cast<float>(sound->musicVolume / 100.0);
            float inverse = static_cast<float>(1.0 - level);
            float square = static_cast<float>(static_cast<double>(inverse) * inverse);
            float fourth = static_cast<float>(static_cast<double>(square) * square);
            float gain = static_cast<float>(1.0 - fourth);
            sound->effectAttenuation = -5000 - static_cast<int>(gain * -5000.0);
        }
        else sound->effectAttenuation = -10000;
    }
    return 0;
}
