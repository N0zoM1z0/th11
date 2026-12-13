#include <stddef.h>

// The writer's physical two payload areas and their independent cursors.
struct ReplaySegmentPayloadView
{
    unsigned char events[0x1518];
    unsigned char *eventEnd;
    unsigned char secondary[0x18a0 - 0x151c];
    unsigned char *secondaryEnd;
    int SecondaryBytes() const;
    int TotalBytes() const;
};
typedef char ReplayPayloadSecondaryOffset[(offsetof(ReplaySegmentPayloadView, secondary) == 0x151c) ? 1 : -1];

int ReplaySegmentPayloadView::SecondaryBytes() const
{
    return static_cast<int>(secondaryEnd - secondary);
}

int ReplaySegmentPayloadView::TotalBytes() const
{
    return static_cast<int>((eventEnd - events) / 6) * 6 +
           static_cast<int>(secondaryEnd - secondary);
}

int __stdcall ReplaySegmentEventBytes(const ReplaySegmentPayloadView *self)
{
    return static_cast<int>((self->eventEnd - self->events) / 6) * 6;
}

int __stdcall ReplaySegmentEventCount(const ReplaySegmentPayloadView *self)
{
    return static_cast<int>(self->eventEnd - self->events) / 6;
}

int __stdcall AppendReplaySegmentEvent(ReplaySegmentPayloadView *self,
    unsigned short current, unsigned short pressed, unsigned short released)
{
    reinterpret_cast<unsigned short *>(self->eventEnd)[0] = current;
    reinterpret_cast<unsigned short *>(self->eventEnd)[1] = pressed;
    reinterpret_cast<unsigned short *>(self->eventEnd)[2] = released;
    self->eventEnd += 6;
    return (self->eventEnd - self->events) / 6 >= 900;
}

int __stdcall AppendReplaySegmentSample(ReplaySegmentPayloadView *self, unsigned char sample)
{
    *self->secondaryEnd = sample;
    ++self->secondaryEnd;
    return self->secondaryEnd - self->secondary >= 30;
}
