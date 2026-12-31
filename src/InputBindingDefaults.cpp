#include "InputBindingDefaults.hpp"

// Physical input binding layout. The original nominal interface/TU is not
// known; these offsets are derived from all 98 bytes of the native initializer.
struct InputBindingDefaultsView
{
    unsigned char unused000[0x134];
    short bindings[9];
    InputBindingDefaultsView *InitializeInputBindingDefaults();
};

// TH11 Japanese v1.00a 0x459BD0..0x459C31: the nine original WORD defaults.
InputBindingDefaultsView *InputBindingDefaultsView::InitializeInputBindingDefaults()
{
    SetDefaultInputBindings(bindings);
    return this;
}
