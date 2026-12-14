#include "Front.hpp"
#include <new>

FrontInf *__stdcall ReleaseRetainedFrontStorage(FrontInf *self)
{
    self->~FrontInf();
    ::operator delete(self);
    return self;
}
