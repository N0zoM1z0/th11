#include "Front.hpp"
#include <new>

extern "C" FrontInf *__stdcall RetainedConstructorProbe(FrontInf *first, FrontInf *second)
{
    new (first) FrontInf;
    return new (second) FrontInf;
}
