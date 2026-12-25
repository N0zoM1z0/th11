// The native program calls SelectMenuItem with many different values, so its
// value argument stays in a register. A link context whose only callers pass
// one global lets VC9 propagate that global into the callee. This caller keeps
// the argument dynamic. It contains no game logic and owns no exact function.
#include "MenuPrimary.hpp"

extern "C" __declspec(dllexport) int __stdcall MenuSelectorCallerProbe(
    SecondaryDebugSelectionView *selection, int value)
{
    return SelectMenuItem(selection, value);
}
