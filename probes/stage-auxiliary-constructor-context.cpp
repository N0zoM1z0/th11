#include "StageAuxiliary.hpp"
#include <new>

// Construct in independently supplied storage, retaining the actual class
// constructor rather than substituting a manually initialized memory view.
extern "C" StageAuxiliaryView *__stdcall StageAuxiliaryConstructorProbe(
    StageAuxiliaryView *first, StageAuxiliaryView *second)
{
    new (first) StageAuxiliaryView;
    return new (second) StageAuxiliaryView;
}
