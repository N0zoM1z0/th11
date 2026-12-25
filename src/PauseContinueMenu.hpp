#pragma once
#include "PauseMenu.hpp"
#include "SecondaryEmitterAnimation.hpp"

// The pause session object: the pause menu plus the animation file that its
// follow-up menus draw from. This is not an original class name.
struct PauseContinueMenuView : PauseMenuView
{
    PauseContinueMenuView();
    ~PauseContinueMenuView();
    int Update();

    AnimationFileView *file;
};
typedef char PauseContinueFileOffset[(offsetof(PauseContinueMenuView, file) == 0x2dc) ? 1 : -1];

extern PauseContinueMenuView *g_SecondaryPauseSession;

void __stdcall UpdatePauseContinueMenu(PauseContinueMenuView *self);
// Full game-over state20..26 owner, separate from continuation states12..19.
void __stdcall UpdatePauseGameOverMenu(PauseContinueMenuView *self);
void __cdecl CommitPauseMenuScore();
void __stdcall ClosePauseContinueMenu(PauseMenuView *self);
void __stdcall ShowPauseMenuAnimationTree(const AnimationVmId &id);
AnimationVmId __stdcall CreateDefaultSecondaryDrawAnimationVmId(AnimationFileView *file, int script);

// 0042D850; LTCG passes the menu in ESI.
void __stdcall PreparePauseContinueRecords(PauseMenuView *self);
