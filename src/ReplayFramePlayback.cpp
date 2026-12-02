#include "ReplayFramePlayback.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"

extern void *g_ReplayRecordingGate;
void __stdcall EnterSecondaryContinueMenu();

namespace
{
struct PlaybackFrameHeader
{
    unsigned int unknown000;
    int frames;
};

inline const unsigned short *PlaybackKeys(ReplayStateView *self)
{
    return reinterpret_cast<const unsigned short *>(
        self->stageLinks[self->recordingStage].eventsBeginCopy);
}
}

int __stdcall PlayReplayInputFrame(ReplayStateView *self)
{
    if (g_ReplayRecordingGate)
    {
        ReplayInputRepeatView *input = reinterpret_cast<ReplayInputRepeatView *>(&g_InputState);
        if (self->recordingStage >= 0)
        {
            input->previous = input->current;
            if (static_cast<int>(self->stageLinks[self->recordingStage].unknown014) <
                static_cast<PlaybackFrameHeader *>(self->stageLinks[self->recordingStage].stageHeader)->frames)
            {
                const unsigned short *keys = PlaybackKeys(self);
                if (keys[0] == 0xffff && keys[1] == 0xffff && keys[2] == 0xffff)
                    EnterSecondaryContinueMenu();
                input->current = PlaybackKeys(self)[0];
                input->pressed = PlaybackKeys(self)[1];
                input->released = PlaybackKeys(self)[2];
                *reinterpret_cast<unsigned char *>(&self->unknown1c8) =
                    *self->stageLinks[self->recordingStage].eventsEndCopy;
                self->stageLinks[self->recordingStage].eventsBeginCopy += 6;
                if (self->frame % 30 == 0)
                    ++self->stageLinks[self->recordingStage].eventsEndCopy;
            }
            else
            {
                input->current = 0;
                input->pressed = 0;
                input->released = 0;
            }
            ++self->stageLinks[self->recordingStage].unknown014;
        }
        else
        {
            input->current = 0;
            input->pressed = 0;
            input->released = 0;
        }
        ++self->frame;
    }
    return 1;
}

int __fastcall ReplayPlaybackUpdate(void *context)
{
    return PlayReplayInputFrame(static_cast<ReplayStateView *>(context));
}
