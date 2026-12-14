#include "SoundQueue.hpp"
SoundTrackRecord *__stdcall ReadRetainedMusicTrack(MusicDecoderView *);
MusicDecoderView *__stdcall ReadRetainedMusicDecoder(MusicSoundBaseView *);

extern "C" void *__stdcall RetainedMusicAccessorsProbe(
    MusicDecoderView *decoder, MusicSoundBaseView *sound, int query)
{
    if (query) return ReadRetainedMusicTrack(decoder);
    return ReadRetainedMusicDecoder(sound);
}
