struct ReplayFileHeaderStorageView;
struct ReplaySegmentStorageView;

void __stdcall InitializeReplayFileHeader(ReplayFileHeaderStorageView *);
ReplaySegmentStorageView *__stdcall InitializeReplaySegmentStorage(ReplaySegmentStorageView *);

extern "C" ReplaySegmentStorageView *__stdcall ReplayStorageConstructorsProbe(
    ReplayFileHeaderStorageView *header, ReplaySegmentStorageView *segment)
{
    InitializeReplayFileHeader(header);
    return InitializeReplaySegmentStorage(segment);
}
