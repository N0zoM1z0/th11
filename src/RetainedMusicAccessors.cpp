#include "SoundQueue.hpp"

// Independently retained pointer reads. Their original nominal owners
// remain uncertain; both fields have established physical layouts.
SoundTrackRecord *__stdcall ReadRetainedMusicTrack(MusicDecoderView *self)
{
    return self->record;
}

MusicDecoderView *__stdcall ReadRetainedMusicDecoder(MusicSoundBaseView *self)
{
    return self->decoder;
}
