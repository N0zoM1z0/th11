#include "RuntimeGameLifetime.hpp"
#include <new>

GameInf *__stdcall ReleaseRuntimeGameStorage(GameInf *self)
{
    DestroyRuntimeGameScene(self);
    ::operator delete(self);
    return self;
}
