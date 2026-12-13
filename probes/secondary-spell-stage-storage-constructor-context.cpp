#include "SecondarySpellStageOwned.hpp"
#include <new>

extern "C" SecondarySpellStageOwned *__stdcall RetainedConstructorProbe(SecondarySpellStageOwned *first, SecondarySpellStageOwned *second)
{
    new (first) SecondarySpellStageOwned;
    return new (second) SecondarySpellStageOwned;
}
