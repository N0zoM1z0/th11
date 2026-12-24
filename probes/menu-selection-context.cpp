#include "MenuPrimary.hpp"

// Independently supplied selections and values keep the selector's register
// arguments; no runtime harness is implied.
extern "C" int __stdcall SelectMenuItemProbe(SecondaryDebugSelectionView *first,
    SecondaryDebugSelectionView *second, int value, int other)
{
    return SelectMenuItem(first, value) + SelectMenuItem(second, other);
}
