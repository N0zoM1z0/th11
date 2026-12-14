#include "Bullet.hpp"
#include <new>

BulletInf *__stdcall ReleaseRetainedBulletManager(BulletInf *self);

extern "C" void *__stdcall RetainedBulletStorageReleaseProbe(BulletInf *value0, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedBulletManager(value0);
    }
    return 0;
}
