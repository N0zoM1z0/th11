#include "RuntimeSoundLoading.hpp"
#include "MusicStream.hpp"
#include "ErrorLog.hpp"
#include "ResourceFile.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *, SoundDeviceView **, SoundUnknownView *);
void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);
void __cdecl TraceSoundQueue(const char *format, ...);
extern const char *g_RuntimeSoundFilenames[46];
extern const char g_RuntimeSoundDeviceError[], g_RuntimeSoundFileError[], g_RuntimeSoundReady[];
extern const char g_RuntimeSoundRiffError[], g_RuntimeSoundWaveError[], g_RuntimeSoundLoadedTrace[];
extern const char g_RuntimeSoundFormatFilename[];

namespace
{
struct RuntimeSoundDevice : SoundDeviceOwnerView
{
    RuntimeSoundDevice() { device = 0; }
    ~RuntimeSoundDevice()
    {
        if (device) { device->Release(); device = 0; }
    }
    __forceinline HRESULT Initialize(HWND window)
    {
        if (device) { device->Release(); device = 0; }
        HRESULT result = DirectSoundCreate8(0, &device, 0);
        if (FAILED(result)) return result;
        result = device->SetCooperativeLevel(window, 2);
        if (FAILED(result)) return result;
        ConfigurePrimarySoundFormat(this);
        return S_OK;
    }
};

__forceinline SoundBufferView **SoundBuffers(SoundManagerQueueView *self)
{
    return reinterpret_cast<SoundBufferView **>(reinterpret_cast<unsigned char *>(self) + 8);
}
__forceinline SoundBufferView *&SilenceBuffer(SoundManagerQueueView *self)
{
    return *reinterpret_cast<SoundBufferView **>(reinterpret_cast<unsigned char *>(self) + 0x608);
}
__forceinline HWND &SoundTimerWindow(SoundManagerQueueView *self)
{
    return *reinterpret_cast<HWND *>(reinterpret_cast<unsigned char *>(self) + 0x60c);
}
}

// 0x448FF0: clear the complete manager and start its device-loading worker.
int __stdcall StartRuntimeSoundLoading(HWND window)
{
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    memset(sound, 0, sizeof(*sound));
    sound->loadingWindow = window;
    sound->effectThread = CreateThread(0, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(RuntimeSoundLoadingThread), sound, 0,
        reinterpret_cast<DWORD *>(&sound->unknown5220));
    return 0;
}

// 0x449040: ask both sound-loading workers to stop.
int __cdecl CancelRuntimeSoundLoading()
{
    reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->stopEffects = 2;
    return 0;
}

// 0x449AD0: synchronously publish one WAV input for the buffer loader.
int __stdcall PreloadRuntimeSoundBuffer(SoundManagerQueueView *self, int index, const char *filename)
{
    unsigned char *loaded = LoadResourceFile(filename, 0, 0);
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(static_cast<SoundManagerQueueView * const volatile &>(self));
    int slot = static_cast<const volatile int &>(index);
    sound->loadingSamples[slot] = loaded;
    return loaded ? 0 : -1;
}

// 0x449B00: publish the music-format records loaded from thbgm.fmt.
int __stdcall LoadRuntimeSoundFormats(SoundManagerQueueView *self)
{
    self->records = reinterpret_cast<SoundTrackRecord *>(LoadResourceFile(g_RuntimeSoundFormatFilename, 0, 0));
    return self->records ? 0 : -1;
}

// 0x449480: publish all pending WAV inputs, then wait for shutdown.
void __cdecl RuntimeSoundReadThread()
{
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    for (int i = 0; i < 46; ++i)
    {
        if (sound->stopEffects == 2) break;
        sound->loadingSamples[i] = LoadResourceFile(g_RuntimeSoundFilenames[i], 0, 0);
        if (!sound->loadingSamples[i])
        {
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundFileError, g_RuntimeSoundFilenames[i]);
            return;
        }
    }
    while (!sound->stopEffects) Sleep(1);
}

// 0x4494F0: start the independent file-reading worker with a local thread ID.
void __cdecl StartRuntimeSoundReadThread()
{
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    DWORD id;
    sound->effectWorker = CreateThread(0, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(RuntimeSoundReadThread), sound, 0, &id);
}

// 0x449660: traverse RIFF chunk headers, using the target's unpadded lengths.
unsigned char *__stdcall FindRuntimeWaveChunk(unsigned char *data, unsigned int &chunkBytes,
    unsigned int bytes, const char *name)
{
    if (bytes > 0)
    {
        do
        {
            chunkBytes = *reinterpret_cast<unsigned int *>(data + 4);
            if (!strncmp(reinterpret_cast<const char *>(data), name, 4))
                return data + 8;
            bytes -= chunkBytes + 8;
            data += chunkBytes + 8;
        } while (bytes);
    }
    return 0;
}

// 0x449790: consume an asynchronously supplied WAV and publish its sound buffer.
int __stdcall LoadRuntimeSoundBuffer(SoundManagerQueueView *self, int index, const char *filename)
{
    if (!self->enabled) return 0;
    SoundBufferView **slot = &SoundBuffers(self)[index];
    if (*slot) { (*slot)->Release(); *slot = 0; }
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(self);
    while (!sound->loadingSamples[index])
    {
        Sleep(10);
        if (reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->stopEffects == 2)
            return 0;
    }
    unsigned char *file = sound->loadingSamples[index];
    sound->loadingSamples[index] = 0;
    if (!file) return -1;
    if (strncmp(reinterpret_cast<const char *>(file), "RIFF", 4))
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundRiffError, filename);
        free(file);
        return -1;
    }
    unsigned char *chunks = file + 4;
    unsigned int bytes = *reinterpret_cast<unsigned int *>(chunks);
    chunks += 4;
    if (strncmp(reinterpret_cast<const char *>(chunks), "WAVE", 4))
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundWaveError, filename);
        free(file);
        return -1;
    }
    chunks += 4;
    const unsigned int chunkSpan = bytes - 12;
    unsigned int chunkBytes;
    unsigned char *formatData = FindRuntimeWaveChunk(chunks, chunkBytes, chunkSpan, "fmt ");
    if (!formatData)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundWaveError, filename);
        free(file);
        return -1;
    }
    SoundWaveFormatView format = *reinterpret_cast<SoundWaveFormatView *>(formatData);
    unsigned char *data = FindRuntimeWaveChunk(chunks, chunkBytes, chunkSpan, "data");
    if (!data)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundWaveError, filename);
        free(file);
        return -1;
    }
    SoundBufferDescription description;
    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.flags = 0x80c8;
    description.bytes = chunkBytes;
    description.format = &format;
    if (FAILED(reinterpret_cast<SoundDeviceOwnerView *>(self)->device->CreateSoundBuffer(
        &description, slot, 0)))
    {
        free(file);
        return -1;
    }
    void *first, *second;
    DWORD firstBytes, secondBytes;
    if (FAILED((*slot)->Lock(0, chunkBytes, &first, &firstBytes, &second, &secondBytes, 0)))
    {
        free(file);
        return -1;
    }
    memcpy(first, data, firstBytes);
    if (secondBytes) memcpy(second, data + firstBytes, secondBytes);
    (*slot)->Unlock(first, firstBytes, second, secondBytes);
    free(file);
    TraceSoundQueue(g_RuntimeSoundLoadedTrace, filename);
    return 0;
}

// 0x449140: create the effects device, silence buffer, timer, and 46 WAV buffers.
int __stdcall InitializeRuntimeSoundDevice(SoundManagerQueueView *self, HWND window)
{
    int *bufferValues = reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(self) + 0x408);
    for (int i = 0; i < 128; ++i) bufferValues[i] = -1;
    for (int i = 0; i < 12; ++i) self->effects.ids[i] = -1;
    RuntimeSoundDevice *owner = new RuntimeSoundDevice;
    self->enabled = reinterpret_cast<int>(owner);
    if (FAILED(owner->Initialize(window)))
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundDeviceError);
        if (self->enabled)
        {
            delete reinterpret_cast<RuntimeSoundDevice *>(self->enabled);
            self->enabled = 0;
        }
        return -1;
    }
    reinterpret_cast<SoundDeviceOwnerView *>(self)->device =
        reinterpret_cast<SoundDeviceOwnerView *>(self->enabled)->device;
    SoundWaveFormatView format;
    SoundBufferDescription description;
    memset(&description, 0, sizeof(description));
    memset(&format, 0, sizeof(format));
    format.extraBytes = 0;
    format.formatTag = 1;
    format.channels = 2;
    format.blockAlign = 4;
    format.bitsPerSample = 16;
    description.format = &format;
    self->thread = 0;
    description.size = sizeof(description);
    description.flags = 0x8008;
    description.bytes = 0x8000;
    format.samplesPerSecond = 44100;
    format.bytesPerSecond = format.samplesPerSecond * format.blockAlign;
    if (FAILED(reinterpret_cast<SoundDeviceOwnerView *>(self)->device->CreateSoundBuffer(
        &description, &SilenceBuffer(self), 0))) return -1;
    void *first, *second;
    DWORD firstBytes, secondBytes;
    if (FAILED(SilenceBuffer(self)->Lock(0, 0x8000, &first, &firstBytes,
        &second, &secondBytes, 0))) return -1;
    memset(first, 0, 0x8000);
    SilenceBuffer(self)->Unlock(first, firstBytes, second, secondBytes);
    SilenceBuffer(self)->Play(0, 0, 1);
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(self);
    sound->musicVolume = 100;
    sound->effectVolume = 100;
    SetTimer(window, 0, 250, 0);
    SoundTimerWindow(self) = window;
    for (int i = 0; i < 46; ++i)
    {
        if (reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->stopEffects == 2)
            return -1;
        if (LoadRuntimeSoundBuffer(&g_SoundManagerQueue, i, g_RuntimeSoundFilenames[i]))
        {
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundFileError, g_RuntimeSoundFilenames[i]);
            return -1;
        }
    }
    AppendLog(&g_RuntimeLog.buffer, g_RuntimeSoundReady);
    return 0;
}

// 0x449100: loading-thread entry, using the published manager and window.
void __cdecl RuntimeSoundLoadingThread()
{
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    InitializeRuntimeSoundDevice(sound, sound->loadingWindow);
    while (!sound->stopEffects) Sleep(1);
    sound->loadingFinished = 1;
}

// 0x449520: release the manager's effects, music, timer and prepared data.
int __cdecl ReleaseRuntimeSoundDevice()
{
    SoundManagerQueueView *self = &g_SoundManagerQueue;
    if (self->records) { free(self->records); self->records = 0; }
    // The native 32-bit loops compare signed addresses within the fixed global owner.
    SoundBufferView **buffers = SoundBuffers(self);
    for (; reinterpret_cast<int>(buffers) < reinterpret_cast<int>(SoundBuffers(self) + 128); ++buffers)
    {
        if (buffers[128]) { buffers[128]->Release(); buffers[128] = 0; }
        if (*buffers) { (*buffers)->Release(); *buffers = 0; }
    }
    RuntimeSoundOwnerView *sound = reinterpret_cast<RuntimeSoundOwnerView *>(self);
    unsigned char **sample = sound->loadingSamples;
    for (; reinterpret_cast<int>(sample) < reinterpret_cast<int>(sound->loadingSamples + 46); ++sample)
        if (*sample) { free(*sample); *sample = 0; }
    if (!self->enabled) return 0;
    KillTimer(SoundTimerWindow(self), 1);
    ClosePreparedMusic(self);
    reinterpret_cast<SoundDeviceOwnerView *>(self)->device = 0;
    SilenceBuffer(self)->Stop();
    if (SilenceBuffer(self)) { SilenceBuffer(self)->Release(); SilenceBuffer(self) = 0; }
    if (g_MusicController)
    {
        delete g_MusicController;
        g_MusicController = 0;
    }
    if (self->enabled)
    {
        delete reinterpret_cast<RuntimeSoundDevice *>(self->enabled);
        self->enabled = 0;
    }
    void **prepared = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(self) + 0x1ec0);
    for (; reinterpret_cast<int>(prepared) < reinterpret_cast<int>(reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(self) + 0x1ec0) + 16); ++prepared)
        if (*prepared) { free(*prepared); *prepared = 0; }
    return 0;
}
