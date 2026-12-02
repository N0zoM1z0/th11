#include "Laser.hpp"

extern "C" void __stdcall LaserLinePatternsProbe(LaserLineInf *self)
{
    self->LaserLineInf::Unknown34();
    self->LaserLineInf::Unknown40();
}

extern "C" int __stdcall LaserPatternSpawnProbe(const void *request, int kind)
{
    return CreateSecondaryHostObject(request, kind);
}
