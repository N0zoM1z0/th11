#include "SecondaryPlayerMovement.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "AnimationVmFactory.hpp"
#include "AnimationSpriteBinding.hpp"

namespace
{
__forceinline int Add(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) + b); }
__forceinline int Subtract(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) - b); }
__forceinline int Negate(int a)
{ return static_cast<int>(0u - static_cast<unsigned int>(a)); }
__forceinline int Product(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) * b); }
__forceinline int Selection(int base)
{
    const volatile int &selection = g_MeshEffectSelection1;
    return Add(Product(base, 3), selection);
}
__forceinline int Selection()
{ return Add(Product(g_MeshEffectSelection0, 3), g_MeshEffectSelection1); }
__forceinline SecondaryControllerHostView *Host()
{ return reinterpret_cast<SecondaryControllerHostView *>(g_SecondaryProgramHost); }
__forceinline SecondaryControllerHudView *Hud()
{ return reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud); }
__forceinline AnimationVmView *EmitterVm(RenderBatchView *renderer, unsigned int id)
{
    if (!id) return 0;
    BoundVmListsView *lists = reinterpret_cast<BoundVmListsView *>(renderer);
    for (BoundVmNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return reinterpret_cast<AnimationVmView *>(node->vm);
    for (BoundVmNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return reinterpret_cast<AnimationVmView *>(node->vm);
    return 0;
}
__forceinline void SignalEmitter(RenderBatchView *renderer, unsigned int id)
{
    AnimationVmView *vm = EmitterVm(renderer, id);
    if (!vm) return;
    reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 1;
    BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
    if (!bound->marker018)
        for (BoundVmNodeView *node = bound->related; node; node = node->next)
            reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 1;
}
__forceinline void MoveScript(SecondaryDamageReferencesView *self, int script)
{
    SecondaryPlayerControllerView *owner = reinterpret_cast<SecondaryPlayerControllerView *>(self);
    BindAnimationScript(self->file, &owner->animation, script);
}
static __forceinline void PositionFocusedMovementVm(AnimationVmId &id,
    const CameraVector &published, CameraVector &position)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm == 0)
    {
        id.value = 0;
        return;
    }
    const AnimationVmId current = id;
    position.x = static_cast<float>(published.x + 32.0 + 192.0);
    position.y = static_cast<float>(published.y + 16.0);
    position.z = published.z;
    PositionSecondaryAnimationRaw(current, &position);
}

__forceinline void SelectOffset(SecondaryEmitterObjectView *emitter, int selection)
{
    emitter->offsets[0] = emitter->offsets[1] = emitter->offsets[selection + 2];
}
}

static __forceinline int ReleaseMovementFocus(AnimationVmId &id, const int &direction)
{
    if (FindAnimationVmById(g_RenderBatch, id))
        SignalSecondaryAnimationEvent(id, 1);
    id.value = 0;
    return direction;
}

int __stdcall UpdateSecondaryPlayerMovement(SecondaryDamageReferencesView *self)
{
    SecondaryPlayerMovementView *owner = reinterpret_cast<SecondaryPlayerMovementView *>(self);
    int dx = 0, dy = 0;
    const ReplayInputRepeatView &gameplayInput = reinterpret_cast<const ReplayInputRepeatView &>(g_InputState);
    unsigned int input = gameplayInput.current;
    if ((input & 0x50) == 0x50) owner->direction = 5;
    else if ((input & 0x60) == 0x60) owner->direction = 7;
    else if ((input & 0x90) == 0x90) owner->direction = 6;
    else if ((input & 0xa0) == 0xa0) owner->direction = 8;
    else if (input & 0x20) owner->direction = 2;
    else if (input & 0x10) owner->direction = 1;
    else if (input & 0x40) owner->direction = 3;
    else if (input & 0x80) owner->direction = 4;
    else owner->direction = 0;

    SecondaryControllerHostView *host = Host();
    if (!host || !host->enabled || owner->auxiliaryTime.current < 4)
    {
        owner->focused = 0;
        owner->blend = 30;
    }
    else owner->focused = (gameplayInput.current >> 3) & 1;

    if (owner->fireCount == 99) dx = -150;
    else if (owner->fireCount == 100) dx = 150;
    else
    {
        if (owner->focused)
        {
            if (!owner->focusedId)
                owner->focusedId = CreateAnimationVmId(g_SecondaryActorFiles->file, 0x4a, 0xb).value;
            switch (owner->direction)
            {
            case 4: dx = owner->focusedSpeed; break;
            case 3: dx = Negate(owner->focusedSpeed); break;
            case 1: dy = Negate(owner->focusedSpeed); break;
            case 2: dy = owner->focusedSpeed; break;
            case 5: dx = Negate(owner->focusedDiagonalSpeed); dy = dx; break;
            case 7: dy = owner->focusedDiagonalSpeed; dx = Negate(dy); break;
            case 6: dx = owner->focusedDiagonalSpeed; dy = Negate(dx); break;
            case 8: dx = owner->focusedDiagonalSpeed; dy = dx; break;
            }
        }
        else
        {
            switch (ReleaseMovementFocus(reinterpret_cast<AnimationVmId &>(owner->focusedId), owner->direction))
            {
            case 4: dx = owner->normalSpeed; break;
            case 3: dx = Negate(owner->normalSpeed); break;
            case 1: dy = Negate(owner->normalSpeed); break;
            case 2: dy = owner->normalSpeed; break;
            case 5: dx = Negate(owner->normalDiagonalSpeed); dy = dx; break;
            case 7: dy = owner->normalDiagonalSpeed; dx = Negate(dy); break;
            case 6: dx = owner->normalDiagonalSpeed; dy = Negate(dx); break;
            case 8: dx = owner->normalDiagonalSpeed; dy = dx; break;
            }
        }
    }

    int script;
    if (!(owner->flags & 2))
    {
        if (dx < 0 && owner->previousX >= 0) MoveScript(self, 1);
        else if (!dx && owner->previousX < 0) MoveScript(self, 2);
        if (dx > 0 && owner->previousX <= 0)
        {
            script = 3;
            goto bindTransition;
        }
        if (!dx && owner->previousX > 0)
        {
            script = 4;
            goto bindTransition;
        }
    }
    else
    {
        if (dx < 0 && owner->previousX >= 0) MoveScript(self, 0x1b);
        else if (!dx && owner->previousX < 0) MoveScript(self, 0x1c);
        if (dx > 0 && owner->previousX <= 0)
        {
            script = 0x1d;
            goto bindTransition;
        }
        if (!dx && owner->previousX > 0)
        {
            script = 0x1e;
            goto bindTransition;
        }
    }
    goto storeMovement;

bindTransition:
    MoveScript(self, script);
storeMovement:
    owner->previousX = dx;
    owner->previousY = dy;

    if (Selection() == 2)
    {
        if (!(gameplayInput.current & 9))
        {
            owner->movingFrames = Add(owner->movingFrames, 1);
            if (owner->movingFrames > 10)
            {
                dx = Add(dx, dx);
                dy = Add(dy, dy);
                AnimationVmId id = CreateAnimationVmId(self->file, 0x13, 0xb);
                AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
                if (vm->file)
                    BindAnimationSprite(reinterpret_cast<AnimationDocumentView *>(vm->file),
                        owner->primarySprite, vm);
                PositionSecondaryAnimationVm(vm, &owner->position);
            }
        }
        else owner->movingFrames = 0;
    }
    owner->movement.x = dx * g_AnimationTimeScale;
    owner->movement.y = dy * g_AnimationTimeScale;
    if (owner->direction) owner->rememberedMovement = owner->movement;
    const int stepX = static_cast<int>(owner->movement.x);
    owner->step.x = stepX;
    const int stepY = static_cast<int>(owner->movement.y);
    owner->fixedPosition.x = Add(owner->fixedPosition.x, stepX);
    owner->fixedPosition.y = Add(owner->fixedPosition.y, stepY);
    owner->step.y = stepY;

    int selectionBase = static_cast<const volatile int &>(g_MeshEffectSelection0);
    if (!Selection(selectionBase))
    {
        UpdateSecondaryPlayerHorizontalWrap(self);
        selectionBase = g_MeshEffectSelection0;
    }
    if (Selection(selectionBase) == 1)
    {
        if (!owner->direction && !(gameplayInput.current & 9))
        {
            owner->stillFrames = Add(owner->stillFrames, 1);
            if (owner->stillFrames > 10) AttractSecondaryPlayerItems();
        }
        else owner->stillFrames = 0;
        selectionBase = g_MeshEffectSelection0;
    }
    if (owner->fireCount < 99)
    {
        if (owner->fixedPosition.x < -0x5c00)
        {
            if (!owner->fireCount && !Selection(selectionBase)) { owner->fireCount = 1; owner->unknown924 = 0; }
            owner->fixedPosition.x = -0x5c00;
        }
        else if (owner->fixedPosition.x > 0x5c00)
        {
            if (!owner->fireCount && !Selection(selectionBase)) { owner->fireCount = 3; owner->unknown924 = 0; }
            owner->fixedPosition.x = 0x5c00;
        }
        if (owner->fixedPosition.y < 0x1000) owner->fixedPosition.y = 0x1000;
        else if (owner->fixedPosition.y > 0xd800) owner->fixedPosition.y = 0xd800;
    }
    CameraVector position;
    owner->position.x = static_cast<float>(owner->fixedPosition.x * (1.0 / 128.0));
    owner->position.y = static_cast<float>(owner->fixedPosition.y * (1.0 / 128.0));
    AnimationVmId &id = reinterpret_cast<AnimationVmId &>(owner->focusedId);
    PositionFocusedMovementVm(id, owner->position, position);
    const int selection = Selection();
    if (selection == 4 && !Hud()->blocked)
    {
        if (gameplayInput.pressed & 0x400)
        {
            owner->multiplier = Add(owner->multiplier, 1) % 5;
            for (int i = 0; i < owner->patternSlot; ++i)
            {
                SecondaryEmitterObjectView *emitter = &owner->emitters[i];
                ReleaseSecondaryAnimation(reinterpret_cast<const AnimationVmId &>(emitter->idB0));
                emitter->idB0 = 0;
                emitter->idB0 = CreateAnimationVmId(self->file, Add(owner->multiplier, 0x22), 0xb).value;
            }
        }
        for (int i = 0; i < 8; ++i)
            SelectOffset(&owner->emitters[i], owner->multiplier);
    }
    if (owner->flags & 8) owner->collapseFrames = Add(owner->collapseFrames, 1);
    RenderBatchView *renderer = g_RenderBatch;
    for (int i = 0; i < 8; ++i)
    {
        SecondaryEmitterObjectView *emitter = &owner->emitters[i];
        if (!emitter->state) continue;
        if (!(owner->flags & 8))
        {
            SecondaryIntegerPair *offset = owner->focused ? &emitter->offsets[1] : &emitter->offsets[0];
            emitter->pending = owner->fixedPosition + *offset;
            if (emitter->onUpdate) emitter->onUpdate(emitter);
        }
        else
        {
            emitter->pending.x = owner->fixedPosition.x;
            emitter->pending.y = owner->fixedPosition.y;
            if (owner->collapseFrames >= 30)
            {
                emitter->state = 0;
                SignalEmitter(renderer, emitter->idB0);
                SignalEmitter(renderer, emitter->idB4);
                owner->patternSlot = 0;
                continue;
            }
        }
        if (emitter->refresh)
        {
            emitter->refresh = 0;
            emitter->position.x = emitter->pending.x;
            emitter->position.y = emitter->pending.y;
        }
        else if (owner->blend >= 30)
        {
            SecondaryIntegerPair delta = (emitter->pending - emitter->position) * owner->blend / 100;
            if (delta.x || delta.y) emitter->position += delta;
            else emitter->position = emitter->pending;
        }
        position.x = static_cast<float>(emitter->position.x * (1.0 / 128.0));
        position.y = static_cast<float>(emitter->position.y * (1.0 / 128.0));
        position.z = 0.0f;
        PositionSecondaryAnimation(emitter->idB0, &position);
        PositionSecondaryAnimation(emitter->idB4, &position);
        renderer = g_RenderBatch;
    }
    return 0;
}

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (!vm) return;
    reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = event;
    BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
    if (!bound->marker018)
        for (BoundVmNodeView *node = bound->related; node; node = node->next)
            reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = event;
}
