#include "StageMesh.hpp"
#include "HintLoading.hpp"
#include <stddef.h>
#include <string.h>

struct AuxiliaryEffectSetup
{
    CameraVector position;
    unsigned int rest[10];
};

struct AuxiliaryEffectVmView
{
    unsigned char unknown000[0x3e8];
    CameraVector position;
    unsigned char unknown3f4[0xc];
    AuxiliaryEffectSetup *setup;
    unsigned char unknown404[0xc];
    unsigned int value410, value414;
};

struct AuxiliaryEffectDefinition
{
    short script;
    unsigned short unknown002;
    int (__fastcall *callback)(AnimationVmView *, const AuxiliaryEffectSetup *);
    unsigned int value410, value414;
};

struct AuxiliaryMeshListNode
{
    HintRecordLink link;
    unsigned int unknown00c, unknown010;
    StageScriptMesh *mesh;
    unsigned int value410, value414;
};

struct AuxiliaryEffectOwnerView
{
    unsigned char unknown000[0x10];
    AnimationFileView *file;
    unsigned int unknown014;
    HintRecordLink meshList;

    AnimationVmId CreateEffect(int index, const AuxiliaryEffectSetup *setup);
};

typedef char AuxiliaryMeshNodeSize[(sizeof(AuxiliaryMeshListNode) == 0x20) ? 1 : -1];
typedef char AuxiliarySetupSize[(sizeof(AuxiliaryEffectSetup) == 0x34) ? 1 : -1];
typedef char AuxiliaryDefSize[(sizeof(AuxiliaryEffectDefinition) == 0x10) ? 1 : -1];
extern const AuxiliaryEffectDefinition g_AuxiliaryEffectDefinitions[];

int __fastcall InstallAuxiliaryEffectSetup(AnimationVmView *vm, const AuxiliaryEffectSetup *source)
{
    AuxiliaryEffectVmView *effect = reinterpret_cast<AuxiliaryEffectVmView *>(vm);
    AuxiliaryEffectSetup *setup = new AuxiliaryEffectSetup;
    effect->setup = setup;
    memcpy(setup, source, sizeof(*setup));
    effect->position = setup->position;
    return 0;
}

const AuxiliaryEffectDefinition g_AuxiliaryEffectDefinitions[] =
{
    {74, 0, InstallAuxiliaryEffectSetup, 0, 0},
    {-1, 0, InstallAuxiliaryEffectSetup, 0, 0},
};

AnimationVmId AuxiliaryEffectOwnerView::CreateEffect(int index, const AuxiliaryEffectSetup *setup)
{
    const AuxiliaryEffectDefinition &definition = g_AuxiliaryEffectDefinitions[index];
    AnimationVmId result(0);
    if (definition.script >= 0)
    {
        result.value = CreateAnimationVmId(file, definition.script, 0x16).value;
        AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, result);
        if (!vm)
            result.value = 0;
        if (definition.callback)
            definition.callback(vm, setup);
        AuxiliaryEffectVmView *effect = reinterpret_cast<AuxiliaryEffectVmView *>(vm);
        effect->value410 = definition.value410;
        effect->value414 = definition.value414;
    }
    else if (definition.script == -1)
    {
        AuxiliaryMeshListNode *node = new AuxiliaryMeshListNode();
        meshList.Append(&node->link);
        node->mesh = new StageScriptMesh(16, 16, 0);
        node->value410 = definition.value410;
        node->value414 = definition.value414;
    }
    return result;
}
