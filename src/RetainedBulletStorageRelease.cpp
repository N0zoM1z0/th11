#include "Bullet.hpp"
#include <new>

// Retained storage release after the real object destructor.

BulletInf *__stdcall ReleaseRetainedBulletManager(BulletInf *self)
{
    self->~BulletInf();
    ::operator delete(self);
    return self;
}
