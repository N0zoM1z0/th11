#include "StageAuxiliary.hpp"
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"

int __stdcall DrawSecondaryEffect(MeshEffectControllerView *self);
int __stdcall UpdateStageAuxiliaryMode1Effect(StageAuxiliaryView *self);
int __stdcall UpdateStageAuxiliaryMode2Effect(StageAuxiliaryView *self);
int __stdcall UpdateStageAuxiliaryMode3Effect(StageAuxiliaryView *self);
int __stdcall UpdateStageAuxiliaryMode4Effect(StageAuxiliaryView *self);
int __stdcall UpdateStageAuxiliaryMode5Effect(StageAuxiliaryView *self);

// 0x4067A0: separate six-way effect dispatch, not the timer updater at 406620.
int __stdcall DispatchStageAuxiliaryEffect(StageAuxiliaryView *self)
{
    if (self->effectActive)
    {
        unsigned int mode = static_cast<unsigned int>(g_MeshEffectSelection0) * 3u
            + static_cast<unsigned int>(g_MeshEffectSelection1);
        switch (mode)
        {
        case 0:
            DrawSecondaryEffect(reinterpret_cast<MeshEffectControllerView *>(self));
            break;
        case 1:
            UpdateStageAuxiliaryMode1Effect(self);
            break;
        case 2:
            UpdateStageAuxiliaryMode2Effect(self);
            break;
        case 3:
            UpdateStageAuxiliaryMode3Effect(self);
            break;
        case 4:
            UpdateStageAuxiliaryMode4Effect(self);
            break;
        case 5:
            UpdateStageAuxiliaryMode5Effect(self);
            break;
        }
    }
    return 0;
}
