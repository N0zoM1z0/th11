#include <string.h>
#pragma intrinsic(strcpy)
#include "SecondarySpellStage.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "FormattedTextureText.hpp"
#include "VmBindings.hpp"
#include "MeshEffects.hpp"

// Physical, independently owned globals. The literal addresses below
// describe observed data; no second copies are allocated by this TU.
struct SpellStageRuntimeView
{
    unsigned char unknown000[0x184ac];
    AnimationFileView *file;
};
struct SpellStageEventView
{
    unsigned char unknown000[0x14];
    int count;
    unsigned char unknown018[4];
    SecondaryActorManagerView *primaryActor;
    unsigned char unknown020[0x48 - 0x20];
    AnimationFileView *file;
};
struct SpellAttemptRecordView
{
    char name[0x80];
    int unknown080;
    int attempts;
    unsigned char unknown088[8];
};
typedef char SpellAttemptRecordSize[(sizeof(SpellAttemptRecordView) == 0x90) ? 1 : -1];
typedef char SpellAttemptCountOffset[
    (offsetof(SpellAttemptRecordView, attempts) == 0x84) ? 1 : -1];

struct SpellRecordStatusView
{
    unsigned char unknown000[0x10];
    int mode;
};

extern SpellStageRuntimeView *g_StageSpellRuntime;       // 0x004A8D58
extern SpellRecordStatusView *g_StageSpellRecordStatus;  // 0x004A8EB8
extern unsigned char *g_StageSpellRecordData;            // 0x004A8EBC
extern AnimationFileView *g_StageSpellOverlayFile;       // 0x004C3808
extern int g_StageSpellLevel, g_StageSpellDifficulty;    // 0x004A5720, 0x004A5728
extern int g_StageSpellProgress;                         // 0x004A5730
struct MeshEffectEventView;
extern MeshEffectEventView *g_MeshEffectEvent;
void __stdcall ResetAndBindStageAnimationVm(
    AnimationVmView *vm, AnimationFileView *file, int scriptId);

typedef char StageSpellRuntimeFileOffset[
    (offsetof(SpellStageRuntimeView, file) == 0x184ac) ? 1 : -1];
typedef char StageSpellEventActorOffset[
    (offsetof(SpellStageEventView, primaryActor) == 0x1c) ? 1 : -1];
typedef char StageSpellEventFileOffset[
    (offsetof(SpellStageEventView, file) == 0x48) ? 1 : -1];

namespace
{
struct StageSpellIdSlot
{
    AnimationVmId id;
};
}

// Reuse caller-owned storage for the factory result. There is no placement
// deallocator because the storage belongs to the initializer's stack frame.
__forceinline void *operator new(size_t, StageSpellIdSlot &slot)
{
    return &slot.id;
}

namespace
{
__forceinline SpellStageEventView *EventOwner()
{
    return reinterpret_cast<SpellStageEventView *>(g_MeshEffectEvent);
}
__forceinline SecondarySpellStageView *StageOwner()
{
    return reinterpret_cast<SecondarySpellStageView *>(g_MeshEffectSpell);
}

// The original copies all characters, including the terminator. The player
// data file controls spell-name length; no bound check was present natively.
__forceinline void CopyStageSpellName(char *output, const char *name)
{
    strcpy(output, name);
}

__forceinline void BindStageSpellVm(
    AnimationVmView *vm, AnimationFileView *file, int script)
{
    ResetAnimationVm(vm);
    unsigned char *bytes = reinterpret_cast<unsigned char *>(vm);
    bytes[0x41d] = 0x10;
    bytes[0x41c] = 0x10;
    BindAnimationScript(file, script, vm);
}

__forceinline AnimationVmId &CreateStageSpellId(
    StageSpellIdSlot &slot, AnimationFileView *file, int script)
{
    return *new (slot) AnimationVmId(CreateAnimationVmId(file, script, 0x16));
}

__forceinline void CreateStageSpellOverlayVm(StageSpellIdSlot &created, int script)
{
    CreateStageSpellId(created, EventOwner()->file, script);
}

// The native searches the embedded draw-node list by the child VM's
// signed script ID. A missing child is not silently substituted by
// an unrelated current VM or a fake default animation.
__forceinline AnimationVmView *FindStageSpellChild(
    AnimationVmView *root, short scriptId)
{
    for (AnimationVmNode *node = &root->drawNode; node; node = node->next)
        if (static_cast<short>(node->vm->scriptId) == scriptId)
            return node->vm;
    return 0;
}

__forceinline void SetStageSpellChildDuration(
    AnimationVmView *root, short scriptId, int duration)
{
    AnimationVmView *child = FindStageSpellChild(root, scriptId);
    // The original stores through the result without adding a guard.
    child->duration3bc = duration;
}
}

// Complete TH11 0x40C650..0x40CD5F owner, including the switch table.
// The original VC9 /GL caller passes the string in EAX and two integer
// arguments on the stack; the source signature leaves that private
// calling convention for a real whole-caller LTCG compilation.
void __stdcall InitializeSecondarySpellStage(
    const char *spellName, int spellIndex, int duration)
{
    SecondarySpellStageView *stage = StageOwner();

    if (!(stage->time.flags & 1))
    {
        stage->time.fraction = 0.0f;
        stage->time.current = 0;
        stage->time.previous = -999999;
        stage->time.scale = &g_AnimationTimeScale;
        stage->time.flags |= 1;
    }
    stage->time.fraction = 0.0f;
    stage->time.current = 0;
    stage->time.previous = -1;
    stage->spellIndex = spellIndex;
    CopyStageSpellName(stage->name, spellName);
    stage->flags = (stage->flags & ~0x18u) | 3u;

    if (g_StageSpellRecordStatus->mode != 1)
    {
        unsigned char *records = g_StageSpellRecordData;
        const int spellOffset = spellIndex * 0x90;
        const int category = g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1;
        CopyStageSpellName(reinterpret_cast<char *>(records +
            category * 0x68d4 + spellOffset + 0x66c), spellName);
        // The native re-reads the selectors after the unbounded name copy.
        const int character = static_cast<const volatile int &>(g_MeshEffectSelection0);
        const int shot = static_cast<const volatile int &>(g_MeshEffectSelection1);
        const int countCategory = character * 3 + shot;
        SpellAttemptRecordView *firstRecord = reinterpret_cast<SpellAttemptRecordView *>(
            records + countCategory * 0x68d4 + spellOffset + 0x66c);
        if (firstRecord->attempts < 99999) ++firstRecord->attempts;
        SpellAttemptRecordView *secondRecord = reinterpret_cast<SpellAttemptRecordView *>(
            records + spellOffset + 0x27b64);
        CopyStageSpellName(secondRecord->name, spellName);
        if (secondRecord->attempts < 99999) ++secondRecord->attempts;
    }

    stage->flags &= ~0x20u;
    if (reinterpret_cast<StageAuxiliaryView *>(g_MeshEffectEnemy)->effectActive &&
        g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1 != 5)
        stage->flags |= 0x20u;
    stage->flags &= ~0x40u;
    stage->activeFrames = 1;

    StageSpellIdSlot created;
    stage->followerIds[0] = CreateStageSpellId(created, g_StageSpellRuntime->file, 1).value;
    stage->followerIds[1] = CreateStageSpellId(created, g_StageSpellOverlayFile, 0x4a).value;
    stage->followerIds[2] = CreateStageSpellId(created, g_StageSpellRuntime->file, 2).value;

    AnimationVmView *nameVm = FindAnimationVmById(
        g_RenderBatch, AnimationVmId(stage->followerIds[1]));
    if (!nameVm)
        stage->followerIds[1] = 0;
    FormatRightAlignedTextureText(
        reinterpret_cast<FormattedTextVmView *>(nameVm),
        0xffffffu, 0, 0, 0, spellName);
    QueueMeshEffectSound(14);

    stage->positionVmId = CreateStageSpellId(created,
        g_SecondaryActorFiles->file, 0x8b).value;
    stage->position = EventOwner()->primaryActor->state.world.position;
    PositionSecondaryAnimation(AnimationVmId(stage->positionVmId),
        &stage->position);

    AnimationVmView *effectVm = FindAnimationVmById(
        g_RenderBatch, AnimationVmId(stage->positionVmId));
    if (!effectVm)
        stage->positionVmId = 0;
    SetStageSpellChildDuration(effectVm, 0x89, duration);
    effectVm = FindAnimationVmById(
        g_RenderBatch, AnimationVmId(stage->positionVmId));
    if (!effectVm)
        stage->positionVmId = 0;
    SetStageSpellChildDuration(effectVm, 0x8a, duration);

    stage->scoreDuration = duration;
    stage->score = (g_StageSpellLevel + g_StageSpellDifficulty) * 1000000;
    stage->scoreInitial = stage->score;
    if (stage->scoreInitial >= 100000000)
        stage->scoreInitial = 99999999;

    CreateStageSpellId(created, g_SecondaryActorFiles->file, 0x95);

    switch (g_StageSpellDifficulty)
    {
    case 1:
        BindStageSpellVm(&stage->vm0, EventOwner()->file, 7);
        BindStageSpellVm(&stage->vm1, EventOwner()->file, 8);
        if (spellIndex < 2)
        {
            CreateStageSpellOverlayVm(created, 0xb);
            return;
        }
        CreateStageSpellOverlayVm(created, 0xa);
        return;
    case 2:
        BindStageSpellVm(&stage->vm0, EventOwner()->file, 7);
        BindStageSpellVm(&stage->vm1, EventOwner()->file, 8);
        CreateStageSpellOverlayVm(created, 0xa);
        return;
    case 3:
        BindStageSpellVm(&stage->vm0, EventOwner()->file, 8);
        BindStageSpellVm(&stage->vm1, EventOwner()->file, 9);
        CreateStageSpellOverlayVm(created, 0xb);
        return;
    case 4:
        BindStageSpellVm(&stage->vm0, EventOwner()->file, 0xc);
        BindStageSpellVm(&stage->vm1, EventOwner()->file, 0xd);
        CreateStageSpellOverlayVm(created, 0xf);
        return;
    case 5:
        BindStageSpellVm(&stage->vm0, EventOwner()->file, 0x10);
        BindStageSpellVm(&stage->vm1, EventOwner()->file, 0x11);
        if (spellIndex < 0x7a)
            return;
        CreateStageSpellOverlayVm(created, 0x13);
        return;
    case 6:
        if (g_StageSpellProgress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, EventOwner()->file, 0x15);
            ResetAndBindStageAnimationVm(&stage->vm1, EventOwner()->file, 0x16);
            CreateStageSpellOverlayVm(created, 0x17);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, EventOwner()->file, 0x12);
        ResetAndBindStageAnimationVm(&stage->vm1, EventOwner()->file, 0x11);
        CreateStageSpellOverlayVm(created, 0x14);
        return;
    case 7:
        if (g_StageSpellProgress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, EventOwner()->file, 0xb);
            ResetAndBindStageAnimationVm(&stage->vm1, EventOwner()->file, 0xc);
            CreateStageSpellOverlayVm(created, 0xd);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, EventOwner()->file, 7);
        ResetAndBindStageAnimationVm(&stage->vm1, EventOwner()->file, 8);
        CreateStageSpellOverlayVm(created, 0xa);
        return;
    default:
        return;
    }
}
