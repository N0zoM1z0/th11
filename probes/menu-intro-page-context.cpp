#include "MenuPrimary.hpp"
#include "AnimationVmFactory.hpp"
#include "MeshEffects.hpp"

int __stdcall UpdateMenuIntroPage(MenuControllerView *self);

extern "C" int __stdcall MenuIntroPageProbe(MenuControllerView *self)
{
    return UpdateMenuIntroPage(self);
}

extern "C" __declspec(dllexport) void __stdcall MenuIntroDynamicInputs(
    MenuControllerView *self, AnimationFileView *file, int page, int state, int script, int layer)
{
    SetConfigurationMenuPage(&self->page, page);
    SetConfigurationMenuState(&self->page, state);
    StartMenuAnimation(self, script);
    CreateAnimationVmId(file, script, layer);
    g_SoundManagerQueue.QueueEffect(script);
}
