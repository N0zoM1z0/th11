struct ReplaySegmentLifetimeView;
void __stdcall UnlinkReplayWriteSegment(ReplaySegmentLifetimeView *self);
ReplaySegmentLifetimeView *__stdcall ReleaseReplayWriteSegment(ReplaySegmentLifetimeView *self);
extern "C" ReplaySegmentLifetimeView *__stdcall ReplaySegmentLifetimeProbe(ReplaySegmentLifetimeView *a, ReplaySegmentLifetimeView *b)
{
    UnlinkReplayWriteSegment(a);
    return ReleaseReplayWriteSegment(b);
}
