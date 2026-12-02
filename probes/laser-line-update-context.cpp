#include "Laser.hpp"
extern "C" int __stdcall LaserLineUpdateProbe(LaserLineInf *self)
{
    return self->LaserLineInf::Update();
}
