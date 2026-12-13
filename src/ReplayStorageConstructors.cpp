#include <stddef.h>
#include <string.h>

struct ReplayFileHeaderStorageView
{
    unsigned int magic;
    unsigned short version, unknown006;
    unsigned int unknown008, dataEnd, flags, unknown014, unknown018;
    int compressedSize, rawSize;
};
typedef char ReplayFileHeaderStorageSize[(sizeof(ReplayFileHeaderStorageView) == 0x24) ? 1 : -1];

struct ReplaySegmentStorageView;
struct ReplaySegmentStorageNode
{
    ReplaySegmentStorageView *segment;
    ReplaySegmentStorageNode *next, *previous;
};
struct ReplaySegmentStorageView
{
    unsigned char events[0x1518];
    unsigned char *eventEnd;
    unsigned char secondary[0x18a0 - 0x151c];
    unsigned char *secondaryEnd;
    ReplaySegmentStorageNode node;
};
typedef char ReplaySegmentStorageSize[(sizeof(ReplaySegmentStorageView) == 0x18b0) ? 1 : -1];

void __stdcall InitializeReplayFileHeader(ReplayFileHeaderStorageView *self)
{
    memset(self, 0, sizeof(*self));
    self->magic = 0x72313174;
    self->version = 4;
    self->flags = 0x100;
}

ReplaySegmentStorageView *__stdcall InitializeReplaySegmentStorage(ReplaySegmentStorageView *self)
{
    memset(self, 0, sizeof(*self));
    self->secondaryEnd = self->secondary;
    self->eventEnd = self->events;
    self->node.segment = self;
    self->node.next = 0;
    self->node.previous = 0;
    return self;
}
