#include "StageAuxiliary.hpp"
#include "VmBindings.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"

// Five runtime script IDs stored at 0x004A3DFC: original image initially
// contains 48, 50, 52, 54 and 56. Keep the table externally writable.
extern int g_StageAuxiliaryMode4ScriptIds[5];

struct StageMode4VmPlacement
{
    unsigned char unknown000[0x3dc];
    CameraVector local;
    CameraVector position;
    CameraVector translation;
};

typedef char StageMode4LocalOffset[
    (offsetof(StageMode4VmPlacement, local) == 0x3dc) ? 1 : -1];
typedef char StageMode4PositionOffset[
    (offsetof(StageMode4VmPlacement, position) == 0x3e8) ? 1 : -1];
typedef char StageMode4TranslationOffset[
    (offsetof(StageMode4VmPlacement, translation) == 0x3f4) ? 1 : -1];

inline AnimationVmView *FindChildVm(AnimationVmView *root, int script)
{
    for (AnimationVmNode *node = &root->drawNode; node; node = node->next)
        if (static_cast<short>(node->vm->scriptId) == script) return reinterpret_cast<AnimationVmView *>(node->vm);
    return 0;
}
inline CameraVector SumPosition(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}

// Complete 390-byte native 0x4073B0..0x407535 effect. The original walks
// both renderer ID lists and starts each related-node traversal at the VM's
// embedded drawNode, not at its unrelated +0x14 binding-view pointer.
int __stdcall UpdateStageAuxiliaryMode4Effect(StageAuxiliaryView *self)
{
    CameraVector center;
    for (const int *script = g_StageAuxiliaryMode4ScriptIds;
        reinterpret_cast<int>(script) < reinterpret_cast<int>(g_StageAuxiliaryMode4ScriptIds + 5); ++script)
    {
        const unsigned int id = self->animationId040;
        const int scriptId = *script;
        AnimationVmView *root;
        if (!id) root = 0;
        else root = reinterpret_cast<AnimationVmView *>(FindBoundVm(id));
        if (!root)
            self->animationId040 = 0;

        AnimationVmView *child = FindChildVm(root, scriptId);
        if (child)
        {
            const StageMode4VmPlacement &placement =
                *reinterpret_cast<const StageMode4VmPlacement *>(child);
            center = SumPosition(SumPosition(placement.local, placement.position), placement.translation);
            center.x = static_cast<float>(center.x - 224.0);
            center.y = static_cast<float>(center.y - 16.0);

            ClearSceneProjectilesInRadius(&center, child->scale.y, (~SecondaryActorSpell()->flags) & 1, 1);
            ClearSecondaryObjectsInRadius(&center, child->scale.y, (~SecondaryActorSpell()->flags) & 1, 1);
        }
    }
    return 0;
}
