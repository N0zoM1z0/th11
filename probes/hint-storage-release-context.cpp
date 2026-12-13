#include "HintLifetime.hpp"

HintInf *__stdcall ReleaseHintManagerStorage(HintInf *self);

extern "C" HintInf *__stdcall HintStorageReleaseProbe(HintInf *self)
{
    return ReleaseHintManagerStorage(self);
}

extern "C" __declspec(dllexport) HintInf *__fastcall HintStorageReleaseTail(HintInf *self)
{
    return ReleaseHintManagerStorage(self);
}
