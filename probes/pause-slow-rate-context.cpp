float __cdecl ReadPauseSlowRate();

extern "C" float __cdecl PauseSlowRateProbe()
{
    return ReadPauseSlowRate();
}
