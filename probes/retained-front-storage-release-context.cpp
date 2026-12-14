#include "Front.hpp"
#include <new>

FrontInf *__stdcall ReleaseRetainedFrontStorage(FrontInf *self);

extern "C" void *__stdcall RetainedFrontStorageReleaseProbe(FrontInf *self)
{
    return ReleaseRetainedFrontStorage(self);
}
