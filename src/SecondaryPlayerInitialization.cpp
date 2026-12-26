#include "SecondaryPlayerMovement.hpp"
#include "ChainRegistration.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include <stddef.h>

// TH11 v1.00a 0042F8A0..0042FEB4: load the active player animation and
// pattern, register its two chain callbacks, and prepare movement bounds.
// Each unknown global has an observed original-PE address, but its original
// translation unit and data symbol name have not been established.
extern SecondaryPatternConfigurationView *g_SecondaryPlayerPreparedConfiguration;
extern const char *g_SecondaryPlayerPatternFilenames[];
extern int g_SecondaryPlayerPatternCapacity, g_SecondaryPlayerPatternCapacityUnit;
extern const float g_SecondaryPlayerHalfSizeX[];
extern const float g_SecondaryPlayerHalfSizeY[];
extern const float g_SecondaryPlayerHalfSizeZ[];
extern const float g_SecondaryPlayerHalfDepth[];
extern const char g_SecondaryPlayerDataMissingMessage[];
extern const char g_SecondaryPlayerAnimationPath0[], g_SecondaryPlayerAnimationPath1[];

namespace
{
struct SecondaryPlayerConfigurationPrefix
{
    unsigned char unknown000[4];
    // Collision widths at +4/+8/+C, overwritten from the character tables.
    float hitWidth, grazeWidth, itemWidth;
    float normal, focus, diagonal, focusDiagonal;
    int powerLevels, capacityUnit;
};
typedef char SecondaryConfigurationVelocityOffset[
    (offsetof(SecondaryPlayerConfigurationPrefix, normal) == 0x10) ? 1 : -1];
typedef char SecondaryConfigurationPowerOffset[
    (offsetof(SecondaryPlayerConfigurationPrefix, powerLevels) == 0x20) ? 1 : -1];

static __forceinline SecondaryPlayerConfigurationPrefix *Config(
    SecondaryPlayerControllerView *owner)
{
    return reinterpret_cast<SecondaryPlayerConfigurationPrefix *>(owner->configuration);
}

struct SecondaryPatternPowerView { int maximum, unit; };
struct PlayerChainElement : ChainElement
{
    PlayerChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};

static __forceinline ChainElement *CreatePlayerChainElement(
    SecondaryPlayerControllerView *owner, ChainCallback callback)
{
    ChainElement *element = new PlayerChainElement;
    element->callback = callback;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    element->context = owner;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}

static __forceinline void ResetInitialPlayerTime(StageTimerView *timer, int frame)
{
    if (!(timer->flags & 1))
    {
        timer->fraction = 0.0f;
        timer->current = 0;
        timer->previous = -999999;
        timer->scale = &g_AnimationTimeScale;
        timer->flags |= 1;
    }
    timer->current = frame;
    timer->fraction = static_cast<float>(frame);
    timer->previous = frame - 1;
}

struct PlayerVector : CameraVector
{
    PlayerVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};
static __forceinline PlayerVector Minus(const CameraVector &a, const CameraVector &b)
{
    return PlayerVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
static __forceinline PlayerVector Plus(const CameraVector &a, const CameraVector &b)
{
    return PlayerVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
}

// Ordinary source declaration. Native caller 004301B0 pushes one owner,
// and optimizer-private registers for its ten dependencies are not faked.
int __stdcall InitializeSecondaryPlayerController(SecondaryDamageReferencesView *self)
{
    SecondaryPlayerControllerView *owner =
        reinterpret_cast<SecondaryPlayerControllerView *>(self);
    SecondaryPlayerMovementView *movement =
        reinterpret_cast<SecondaryPlayerMovementView *>(owner);

    const char *animationName = g_MeshEffectSelection0 == 0 ?
        g_SecondaryPlayerAnimationPath0 : g_SecondaryPlayerAnimationPath1;
    AnimationDocumentView *document = AcquireAnimationDocument(7, animationName);
    *reinterpret_cast<AnimationDocumentView **>(
        reinterpret_cast<unsigned char *>(owner) + 0x10) = document;
    if (!document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_SecondaryPlayerDataMissingMessage);
        return -1;
    }

    if (g_SecondaryPlayerPreparedConfiguration)
    {
        owner->configuration = g_SecondaryPlayerPreparedConfiguration;
        g_SecondaryPlayerPreparedConfiguration = 0;
    }
    else if (LoadSecondaryProjectilePatterns(self, g_SecondaryPlayerPatternFilenames[
                 g_MeshEffectSelection1 + g_MeshEffectSelection0 * 3]))
    {
        AppendLog(&g_RuntimeLog.buffer, g_SecondaryPlayerDataMissingMessage);
        return -1;
    }

    ChainElement *update = CreatePlayerChainElement(
        owner, reinterpret_cast<ChainCallback>(UpdateSecondaryPlayerCallback));
    AddToUpdateChain(update, 16);
    *reinterpret_cast<ChainElement **>(
        reinterpret_cast<unsigned char *>(owner) + 8) = update;

    ChainElement *draw = CreatePlayerChainElement(
        owner, reinterpret_cast<ChainCallback>(DrawSecondaryPlayerCallback));
    AddToDrawChain(draw, 22);
    *reinterpret_cast<ChainElement **>(
        reinterpret_cast<unsigned char *>(owner) + 12) = draw;

    AnimationFileView *const file = *reinterpret_cast<AnimationFileView **>(
        reinterpret_cast<unsigned char *>(owner) + 0x10);
    AnimationVmView *const animation = &owner->animation;
    ResetAnimationVm(animation);
    animation->unknown40c[0x10] = animation->unknown40c[0x11] = 16;
    BindAnimationScript(file, animation, 0);

    owner->position.x = 0.0f;
    owner->position.y = 400.0f;
    owner->x = 0;
    owner->y = 0xc800;

    SecondaryPlayerConfigurationPrefix *preset = Config(owner);
    const double speedScale = 128.0;
    movement->normalSpeed = static_cast<int>(preset->normal * speedScale);
    movement->focusedSpeed = static_cast<int>(preset->focus * speedScale);
    movement->normalDiagonalSpeed = static_cast<int>(preset->diagonal * speedScale);
    movement->focusedDiagonalSpeed = static_cast<int>(
        preset->focusDiagonal * speedScale);
    SecondaryPatternPowerView &power = *reinterpret_cast<SecondaryPatternPowerView *>(&g_SecondaryPlayerPatternCapacity);
    power.maximum = Config(owner)->capacityUnit * Config(owner)->powerLevels;
    power.unit = Config(owner)->capacityUnit;

    // The original timer begins at -1, with previous -2, then advances.
    ResetInitialPlayerTime(&owner->patternTime, -1);

    Config(owner)->hitWidth = g_SecondaryPlayerHalfSizeX[g_MeshEffectSelection0];
    Config(owner)->itemWidth = g_SecondaryPlayerHalfSizeZ[g_MeshEffectSelection0];
    Config(owner)->grazeWidth = g_SecondaryPlayerHalfSizeY[g_MeshEffectSelection0];

    owner->halfSize.x = owner->halfSize.y = static_cast<float>(Config(owner)->hitWidth * 0.5);
    owner->halfSize.z = 5.0f;
    // The original initializes the diagonal field from table 004A7AB0 and
    // reloads that SAME table for the second collision extent at 0042FB50.
    // The focus/Y table is 004A7AC0 and must not be substituted here.
    owner->size.x = owner->size.y =
        static_cast<float>(g_SecondaryPlayerHalfSizeZ[g_MeshEffectSelection0] * 0.5);
    owner->size.z = 5.0f;
    owner->otherSize.x = owner->otherSize.y =
        static_cast<float>(g_SecondaryPlayerHalfDepth[g_MeshEffectSelection0] * 0.5);
    owner->otherSize.z = 5.0f;

    // The original evaluates the extent before the position in the
    // maximum-corner FADDs; keep that source operand order across all four.
    owner->minimum = Minus(owner->position, owner->halfSize);
    owner->maximum = Plus(owner->halfSize, owner->position);
    owner->scaledMinimum = Minus(owner->position, owner->size);
    owner->scaledMaximum = Plus(owner->size, owner->position);
    owner->otherMinimum = Minus(owner->position, owner->otherSize);
    owner->otherMaximum = Plus(owner->otherSize, owner->position);
    owner->fullMinimum = Minus(owner->position, owner->otherSize);
    owner->fullMaximum = Plus(owner->otherSize, owner->position);

    ResetInitialPlayerTime(&owner->stateTime, 0);

    ResetInitialPlayerTime(&owner->statusTime, 120);
    movement->patternSlot = 0;
    movement->blend = 30;
    return 0;
}
