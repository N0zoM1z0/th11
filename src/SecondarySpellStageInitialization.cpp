#include "SecondaryActorInstructionControl.hpp"
#include <string.h>
#pragma intrinsic(strcpy)
#include "SecondarySpellStage.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "AsciiLifecycle.hpp"
#include "FormattedTextureText.hpp"
#include "VmBindings.hpp"
#include "MeshEffects.hpp"

// Physical, independently owned globals. The literal addresses below
// describe observed data; no second copies are allocated by this TU.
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

extern SpellRecordStatusView *g_StageSpellRecordStatus;  // 0x004A8EB8
extern unsigned char *g_StageSpellRecordData;            // 0x004A8EBC
extern AnimationFileView *g_StageSpellOverlayFile;       // 0x004C3808
void __stdcall ResetAndBindStageAnimationVm(
    AnimationVmView *vm, AnimationFileView *file, int scriptId);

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

__forceinline void *operator new(size_t, SpellStartRequest &request)
{
    return request.overlayResult;
}

namespace
{
// The spell inputs are fields of the shared game-state object at 0x004A56E0.
struct SpellGameInputsView
{
    unsigned char unknown000[0x30];
    int character, shot;
    unsigned char unknown038[8];
    int difficulty, unknown044, stage, unknown04c, progress;
};

typedef char SpellGameInputsCharacterOffset[offsetof(SpellGameInputsView, character) == 0x30 ? 1 : -1];
typedef char SpellGameInputsShotOffset[offsetof(SpellGameInputsView, shot) == 0x34 ? 1 : -1];
typedef char SpellGameInputsDifficultyOffset[offsetof(SpellGameInputsView, difficulty) == 0x40 ? 1 : -1];
typedef char SpellGameInputsStageOffset[offsetof(SpellGameInputsView, stage) == 0x48 ? 1 : -1];
typedef char SpellGameInputsProgressOffset[offsetof(SpellGameInputsView, progress) == 0x50 ? 1 : -1];

__forceinline const SpellGameInputsView &SpellGameInputs()
{
    return reinterpret_cast<const SpellGameInputsView &>(g_SecondaryHostSelectionState);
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

template <typename Storage>
__forceinline AnimationVmId &CreateStageSpellId(
    Storage &slot, AnimationFileView *file, int script)
{
    return *new (slot) AnimationVmId(CreateAnimationVmId(file, script, 0x16));
}

__forceinline void CreateStageSpellOverlayVm(SpellStartRequest &request, int script)
{
    // The index is no longer needed on this overlay path.
    CreateStageSpellId(request, SecondaryActorFile(0x48), script);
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
    const char *spellName, SpellStartRequest request, int duration)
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
    stage->spellIndex = request.index;
    CopyStageSpellName(stage->name, spellName);
    stage->flags = (stage->flags & ~0x18u) | 3u;

    if (g_StageSpellRecordStatus->mode != 1)
    {
        unsigned char *records = g_StageSpellRecordData;
        const int spellOffset = request.index * 0x90;
        const int category = SpellGameInputs().character * 3 + SpellGameInputs().shot;
        CopyStageSpellName(reinterpret_cast<char *>(records +
            category * 0x68d4 + spellOffset + 0x66c), spellName);
        // The native re-reads the selectors after the unbounded name copy.
        const int character = static_cast<const volatile int &>(SpellGameInputs().character);
        const int shot = static_cast<const volatile int &>(SpellGameInputs().shot);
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
        SpellGameInputs().character * 3 + SpellGameInputs().shot != 5)
        stage->flags |= 0x20u;
    stage->flags &= ~0x40u;
    stage->activeFrames = 1;

    StageSpellIdSlot created;
    stage->followerIds[0] = CreateStageSpellId(created,
        reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation), 1).value;
    stage->followerIds[1] = CreateStageSpellId(created, g_StageSpellOverlayFile, 0x4a).value;
    stage->followerIds[2] = CreateStageSpellId(created,
        reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation), 2).value;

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
    stage->position = g_SecondaryMaster->Slot(0)->state.world.position;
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
    stage->score = (SpellGameInputs().difficulty + SpellGameInputs().stage) * 1000000;
    stage->scoreInitial = stage->score;
    if (stage->scoreInitial >= 100000000)
        stage->scoreInitial = 99999999;

    CreateStageSpellId(created, g_SecondaryActorFiles->file, 0x95);

    switch (SpellGameInputs().stage)
    {
    case 1:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        if (request.index >= 2)
        {
            CreateStageSpellOverlayVm(request, 0xa);
            return;
        }
        CreateStageSpellOverlayVm(request, 0xb);
        return;
    case 2:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        CreateStageSpellOverlayVm(request, 0xa);
        return;
    case 3:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 8);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 9);
        CreateStageSpellOverlayVm(request, 0xb);
        return;
    case 4:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 0xc);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 0xd);
        CreateStageSpellOverlayVm(request, 0xf);
        return;
    case 5:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 0x10);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 0x11);
        if (request.index < 0x7a)
            return;
        CreateStageSpellOverlayVm(request, 0x13);
        return;
    case 6:
        if (SpellGameInputs().progress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0x15);
            ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0x16);
            CreateStageSpellOverlayVm(request, 0x17);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0x12);
        ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0x11);
        CreateStageSpellOverlayVm(request, 0x14);
        return;
    case 7:
        if (SpellGameInputs().progress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0xb);
            ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0xc);
            CreateStageSpellOverlayVm(request, 0xd);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        CreateStageSpellOverlayVm(request, 0xa);
        return;
    default:
        return;
    }
}

void __stdcall InitializeSecondarySpellStage(const char *spellName, int spellIndex, int duration)
{
    SpellStartRequest request = {spellIndex};
    InitializeSecondarySpellStage(spellName, request, duration);
}
