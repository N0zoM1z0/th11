#include "MenuPrimary.hpp"

void __stdcall ExecuteMenuAnimationEvent2(int script, MenuControllerView *menu);
void __stdcall SignalMenuAnimationEvent(int script, MenuControllerView *menu, short event);
AnimationVmId __stdcall FindMenuAnimationChild(int script, MenuControllerView *menu, int childScript);
int __stdcall HasMenuAnimation(int script, MenuControllerView *menu);
void __cdecl ReleaseMenuPreviewAnimationDocument();
int __cdecl ReadMenuFrontFrame();
int __stdcall ReadMenuPlayerUnlockFlag(const signed char *statistics, int character);
int __stdcall ReadMenuCharacterClearCount(int character, int difficulty);

extern "C" int __stdcall MenuAuxiliaryProbe(MenuControllerView *menu, int script, int child,
    short event, const signed char *statistics, int character, int mode)
{
    switch (mode)
    {
    case 0: ExecuteMenuAnimationEvent2(script, menu); return 0;
    case 1: SignalMenuAnimationEvent(script, menu, event); return 0;
    case 2: return FindMenuAnimationChild(script, menu, child).value;
    case 3: return HasMenuAnimation(script, menu);
    case 4: ReleaseMenuPreviewAnimationDocument(); return 0;
    case 5: return ReadMenuFrontFrame();
    case 6: return ReadMenuPlayerUnlockFlag(statistics, character);
    case 7: SignalAndExecuteConfigurationAnimation(MenuAnimationId(menu, script), event); return 0;
    default: return ReadMenuCharacterClearCount(character, child);
    }
}
