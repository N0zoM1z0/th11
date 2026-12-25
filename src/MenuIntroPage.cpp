#include "MenuPrimary.hpp"
#include "AnimationVmFactory.hpp"
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"
#include "VmBindings.hpp"

// 0x439F30: opening, input and closing for the menu intro page.
int __stdcall UpdateMenuIntroPage(MenuControllerView *self)
{
    if (static_cast<unsigned int>(self->page.state) > 4) return 1;
    switch (self->page.state)
    {
    case 0:
        if (!FindAnimationVmById(g_RenderBatch, MenuAnimationId(self, 0x4f)))
        {
            StartMenuAnimation(self, 0x4f);
            StartMenuAnimation(self, 0x53);
            self->secondaryRootVmId = CreateAnimationVmId(self->page.secondaryFile, 0, 0x16);
        }
        SetConfigurationMenuState(&self->page, 1);
        if (self->page.selection.count)
            self->page.selection.current = self->page.selection.count <= 0 ?
                static_cast<int>(static_cast<unsigned int>(self->page.selection.count) - 1) : 0;
        else
            self->page.selection.current = 0;
        // Fall through to the opening wait.
    case 1:
        if (self->page.time.current > 10)
        {
            SetConfigurationMenuState(&self->page, 2);
            return 1;
        }
        break;
    case 2:
        if (g_InputState.pressed & 0x80103)
        {
            AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, MenuAnimationId(self, 0x53));
            if (vm)
            {
                reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 6;
                BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
                if (!bound->marker018)
                    for (BoundVmNodeView *node = bound->related; node; node = node->next)
                        reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 6;
            }
            SetConfigurationMenuState(&self->page, 4);
            g_SoundManagerQueue.QueueEffect(0x20);
            SignalSecondaryAnimation(&self->secondaryRootVmId.value);
            return 1;
        }
        break;
    case 4:
        if (self->page.time.current >= 30)
            SetConfigurationMenuPage(&self->page, 1);
        break;
    }
    return 1;
}
