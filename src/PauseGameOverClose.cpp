#include "PauseMenu.hpp"

// 0x42E650: begin closing the game-over menu and restore the saved time scale.
void __stdcall ClosePauseGameOverMenu(PauseMenuView *self)
{
    self->state = 26;
    self->time.SetFrame(-1);
    SignalSecondaryAnimation(&self->backdrop.value);
    SignalSecondaryAnimation(&self->root.value);
    g_AnimationTimeScale = self->savedTimeScale;
}
