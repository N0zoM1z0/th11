#include "StageAuxiliary.hpp"
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"

// Each of the six mode updaters has its own maintained C++ owner.
int __stdcall UpdateSecondaryEffect(MeshEffectControllerView *self);
int __stdcall UpdateSecondarySpecialMode1(StageAuxiliaryView *self);
int __stdcall UpdateSecondarySpecialMode2(StageAuxiliaryView *self);
int __stdcall UpdateSecondarySpecialMode3(StageAuxiliaryView *self);
int __stdcall UpdateSecondarySpecialMode4(StageAuxiliaryView *self);
int __stdcall UpdateSecondarySpecialMode5(StageAuxiliaryView *self);

// Native 0x406620..0x406707: 208 instruction bytes and a six-entry
// compiler-generated jump table. This source has no instruction-byte data.
int __stdcall UpdateStageAuxiliary(StageAuxiliaryView *self)
{
    if (!self->effectActive)
        return 1;

    switch (self->effectActive)
    {
    case 1:
    {
        const int mode = static_cast<int>(
            static_cast<unsigned int>(g_MeshEffectSelection0) * 3u +
            static_cast<unsigned int>(g_MeshEffectSelection1));
        switch (mode)
        {
        case 0:
            if (UpdateSecondaryEffect(reinterpret_cast<MeshEffectControllerView *>(self)))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        case 1:
            if (UpdateSecondarySpecialMode1(self))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        case 2:
            if (UpdateSecondarySpecialMode2(self))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        case 3:
            if (UpdateSecondarySpecialMode3(self))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        case 4:
            if (UpdateSecondarySpecialMode4(self))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        case 5:
            if (UpdateSecondarySpecialMode5(self))
            {
                self->effectActive = 0;
                return 1;
            }
            break;
        }
        break;
    }
    }
    AdvanceStageTimer(&self->timer014);
    return 1;
}
