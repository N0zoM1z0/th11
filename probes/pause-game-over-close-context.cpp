#include "PauseMenu.hpp"

void __stdcall ClosePauseGameOverMenu(PauseMenuView *self);

extern "C" void __stdcall PauseGameOverCloseProbe(PauseMenuView *first, PauseMenuView *second)
{
    ClosePauseGameOverMenu(first);
    ClosePauseGameOverMenu(second);
}
