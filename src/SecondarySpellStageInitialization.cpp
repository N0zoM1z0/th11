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
#include "MainRuntime.hpp"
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

// One player block per character and shot, then the totals over all of them.
struct SpellPlayerRecordsView
{
    unsigned char unknown0000[0x66c];
    SpellAttemptRecordView spells[0xae];
    unsigned char unknown68dc[0x68d4 - 0x66c - 0xae * 0x90];
};

struct SpellRecordStatusView
{
    unsigned char unknown000[0x10];
    int mode;
};

extern SpellRecordStatusView *g_StageSpellRecordStatus;  // 0x004A8EB8
extern unsigned char *g_StageSpellRecordData;            // 0x004A8EBC

// The spell overlay file is the main runtime member at +0x588 (0x004C3808).
__forceinline AnimationFileView *StageSpellOverlayFile()
{
    return *reinterpret_cast<AnimationFileView **>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588);
}
void __stdcall ResetAndBindStageAnimationVm(
    AnimationVmView *vm, AnimationFileView *file, int scriptId);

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

__forceinline void CountSpell(SpellPlayerRecordsView *player, int index)
{
    SpellAttemptRecordView *record = &player->spells[index];
    if (record->attempts < 99999)
        ++record->attempts;
}

struct StageSpellVmPairView
{
    unsigned char unknown000[0x41c];
    unsigned char unknown41c;
    unsigned char unknown41d;
};

__forceinline void BindStageSpellVm(
    AnimationVmView *vm, AnimationFileView *file, int script)
{
    ResetAnimationVm(vm);
    int first = 0x10;
    int second = 0x10;
    StageSpellVmPairView *pair = reinterpret_cast<StageSpellVmPairView *>(vm);
    pair->unknown41d = static_cast<unsigned char>(second);
    pair->unknown41c = static_cast<unsigned char>(first);
    BindAnimationScript(file, vm, script);
}

__forceinline void CreateStageSpellOverlayVm(int script)
{
    CreateAnimationVmId(SecondaryActorFile(0x48), script, 0x16);
}

// Resolves a retained child and clears the slot when the child is gone.
__forceinline AnimationVmView *ResolveStageSpellVm(AnimationVmId &slot)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, slot);
    if (!vm)
        slot.value = 0;
    return vm;
}

__forceinline void SetStageSpellVm(AnimationVmId &slot, AnimationFileView *file, int script)
{
    slot = CreateAnimationVmId(file, script, 0x16);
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
    strcpy(stage->name, spellName);
    stage->flags = (stage->flags & ~0x18u) | 3u;

    if (g_StageSpellRecordStatus->mode != 1)
    {
        SpellPlayerRecordsView *players = reinterpret_cast<SpellPlayerRecordsView *>(g_StageSpellRecordData);
        strcpy(players[SpellGameInputs().character * 3 + SpellGameInputs().shot].spells[spellIndex].name, spellName);
        CountSpell(&players[SpellGameInputs().character * 3 + SpellGameInputs().shot], spellIndex);
        strcpy(players[6].spells[spellIndex].name, spellName);
        CountSpell(&players[6], spellIndex);
    }

    stage->flags &= ~0x20u;
    if (reinterpret_cast<StageAuxiliaryView *>(g_MeshEffectEnemy)->effectActive &&
        SpellGameInputs().character * 3 + SpellGameInputs().shot != 5)
        stage->flags |= 0x20u;
    stage->flags &= ~0x40u;
    stage->activeFrames = 1;

    AnimationVmId *followers = reinterpret_cast<AnimationVmId *>(stage->followerIds);
    SetStageSpellVm(followers[0], reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation), 1);
    SetStageSpellVm(followers[1], StageSpellOverlayFile(), 0x4a);
    SetStageSpellVm(followers[2], reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation), 2);

    AnimationVmView *nameVm = ResolveStageSpellVm(followers[1]);
    FormatRightAlignedTextureText(
        reinterpret_cast<FormattedTextVmView *>(nameVm),
        0xffffffu, 0, 0, 0, spellName);
    g_SoundManagerQueue.QueueEffect(14);

    SetStageSpellVm(reinterpret_cast<AnimationVmId &>(stage->positionVmId), g_SecondaryActorFiles->file, 0x8b);
    stage->position = g_SecondaryMaster->Slot(0)->state.world.position;
    PositionSecondaryAnimation(reinterpret_cast<AnimationVmId &>(stage->positionVmId),
        &stage->position);

    AnimationVmView *effectVm = ResolveStageSpellVm(reinterpret_cast<AnimationVmId &>(stage->positionVmId));
    SetStageSpellChildDuration(effectVm, 0x89, duration);
    effectVm = ResolveStageSpellVm(reinterpret_cast<AnimationVmId &>(stage->positionVmId));
    SetStageSpellChildDuration(effectVm, 0x8a, duration);

    stage->scoreDuration = duration;
    const int level = SpellGameInputs().stage;
    const int difficulty = SpellGameInputs().difficulty;
    stage->score = (difficulty + level) * 1000000;
    stage->scoreInitial = stage->score;
    if (stage->scoreInitial >= 100000000)
        stage->scoreInitial = 99999999;

    CreateAnimationVmId(g_SecondaryActorFiles->file, 0x95, 0x16);

    switch (SpellGameInputs().stage)
    {
    case 1:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        if (spellIndex >= 2)
        {
            CreateStageSpellOverlayVm(0xa);
            return;
        }
        CreateStageSpellOverlayVm(0xb);
        return;
    case 2:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        CreateStageSpellOverlayVm(0xa);
        return;
    case 3:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 8);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 9);
        CreateStageSpellOverlayVm(0xb);
        return;
    case 4:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 0xc);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 0xd);
        CreateStageSpellOverlayVm(0xf);
        return;
    case 5:
        BindStageSpellVm(&stage->vm0, SecondaryActorFile(0x48), 0x10);
        BindStageSpellVm(&stage->vm1, SecondaryActorFile(0x48), 0x11);
        if (spellIndex < 0x7a)
            return;
        CreateStageSpellOverlayVm(0x13);
        return;
    case 6:
        if (SpellGameInputs().progress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0x15);
            ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0x16);
            CreateStageSpellOverlayVm(0x17);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0x12);
        ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0x11);
        CreateStageSpellOverlayVm(0x14);
        return;
    case 7:
        if (SpellGameInputs().progress < 0x18)
        {
            ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 0xb);
            ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 0xc);
            CreateStageSpellOverlayVm(0xd);
            return;
        }
        ResetAndBindStageAnimationVm(&stage->vm0, SecondaryActorFile(0x48), 7);
        ResetAndBindStageAnimationVm(&stage->vm1, SecondaryActorFile(0x48), 8);
        CreateStageSpellOverlayVm(0xa);
        return;
    default:
        return;
    }
}
