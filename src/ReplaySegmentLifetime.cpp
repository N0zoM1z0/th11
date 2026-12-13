#include <new>
#include <stddef.h>

struct ReplaySegmentLifetimeView;
struct ReplaySegmentLifetimeNode
{
    ReplaySegmentLifetimeView *segment;
    ReplaySegmentLifetimeNode *next, *previous;
};
struct ReplaySegmentLifetimeView
{
    unsigned char payload[0x18a4];
    ReplaySegmentLifetimeNode node;
};
typedef char ReplaySegmentLifetimeSize[(sizeof(ReplaySegmentLifetimeView) == 0x18b0) ? 1 : -1];

void __stdcall UnlinkReplayWriteSegment(ReplaySegmentLifetimeView *self)
{
    if (self->node.next)
        self->node.next->previous = self->node.previous;
    if (self->node.previous)
        self->node.previous->next = self->node.next;
    self->node.previous = self->node.next = 0;
}

ReplaySegmentLifetimeView *__stdcall ReleaseReplayWriteSegment(ReplaySegmentLifetimeView *self)
{
    if (self->node.next)
        self->node.next->previous = self->node.previous;
    if (self->node.previous)
        self->node.previous->next = self->node.next;
    self->node.next = 0;
    self->node.previous = 0;
    ::operator delete(self);
    return self;
}
