#pragma once
#include "InputState.hpp"

struct RetainedInputStateView : InputStateView
{
    int PressedOrRepeated(unsigned int mask) const;
};
