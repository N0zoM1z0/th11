#include "Laser.hpp"
extern "C" int __stdcall LaserInfiniteInitializationProbe(LaserInfiniteInf *self, void *request)
{
    return self->LaserInfiniteInf::Initialize(request);
}
