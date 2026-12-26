#pragma once

#include "Laser.hpp"

// Inlined line-laser branch of CreateSecondaryHostObject, used when a beam splits.
static __forceinline int SpawnLineLaser(LaserInf *manager, const void *packet)
{
    if (manager->count >= 0x100) return 0;
    manager->nextId++;
    if (manager->nextId < 0x10000) manager->nextId = 0x10000;
    LaserDataInf *laser = new LaserLineInf;
    laser->id = manager->nextId;
    manager->Append(laser);
    laser->Initialize(const_cast<void *>(packet));
    return manager->nextId;
}
