void __cdecl RestoreRuntimeStageSelection();

extern "C" int __cdecl RestoreRuntimeStageSelectionProbe()
{
    RestoreRuntimeStageSelection();
    return 0;
}
