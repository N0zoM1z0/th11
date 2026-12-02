#include "RuntimeSceneOwners.hpp"
#include "RuntimeGameLifetime.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "Front.hpp"
#include "EndingSequence.hpp"
#include "SecondaryReplayState.hpp"
#include <new>

extern int g_TitleMenuThreadState;

void __cdecl ReleaseRuntimeSceneOwners()
{
    GameInf *game = g_Game;
    g_TitleMenuThreadState = 0;
    if (game)
    {
        DestroyRuntimeGameScene(game);
        operator delete(game);
    }
    TitleMenuView *menu = g_TitleMenu;
    if (menu)
    {
        menu->~TitleMenuView();
        operator delete(menu);
    }
    FrontInf *front = g_Front;
    if (front)
    {
        front->~FrontInf();
        operator delete(front);
    }
    EndingSequenceView *ending = g_EndingSequence;
    if (ending)
    {
        ending->~EndingSequenceView();
        operator delete(ending);
    }
    TitleMenuRecordView *replay = reinterpret_cast<TitleMenuRecordView *>(g_SecondaryReplayCurrent);
    if (replay)
    {
        replay->~TitleMenuRecordView();
        operator delete(replay);
    }
}
