// Independent emitted getter of the existing replay mode word.
extern unsigned int g_ReplayModeFlags;

unsigned int __cdecl ReadReplayModeFlags()
{
    return g_ReplayModeFlags;
}
