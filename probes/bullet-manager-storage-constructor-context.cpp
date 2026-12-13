#include "Bullet.hpp"
#include <new>

extern "C" BulletInf *__stdcall RetainedConstructorProbe(BulletInf *first, BulletInf *second)
{
    new (first) BulletInf;
    return new (second) BulletInf;
}
