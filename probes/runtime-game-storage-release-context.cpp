#include "RuntimeGameLifetime.hpp"

GameInf *__stdcall ReleaseRuntimeGameStorage(GameInf *self);
extern "C" GameInf *__stdcall RuntimeGameStorageReleaseProbe(GameInf *self)
{
    return ReleaseRuntimeGameStorage(self);
}
