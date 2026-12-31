#include "../src/SoundQueue.hpp"
#include "../src/RuntimeCritical.hpp"
extern int __stdcall LoadPreparedMusic(SoundManagerQueueView *manager, int index, const char *filename);
extern "C" int __stdcall PreparedMusicLoadProbe(SoundManagerQueueView *manager,
    int index, const char *filename)
{
    return LoadPreparedMusic(manager, index, filename);
}

extern "C" int __stdcall SoundQueueProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context);

extern "C" int __stdcall PreparedMusicQueueProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context)
{
    // Keep the same general unlock used by the real runtime's other sections.
    if (kind == 6)
    {
        LeaveRuntimeCriticalSection(static_cast<MainRuntimeView *>(context), value);
        return 0;
    }
    return SoundQueueProbe(kind, manager, music, opcode, value, text, context);
}
