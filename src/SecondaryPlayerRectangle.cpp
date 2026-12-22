#include "SecondaryPlayerController.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryDamage.hpp"

// Native 0x00431E00..0x00431F6D: full 366-byte player rectangle check.
// The first bounds use caller dimensions scaled by double 1/2; a miss
// falls through to a separate 24.0-pixel proximity rectangle. This is
// not a general-purpose bounding-box intersection or a clamped test.
int __stdcall CheckSecondaryPlayerRectangle(const float *extent,
    const CameraVector *position)
{
    SecondaryPlayerControllerView *owner =
        reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
    struct Point { float x, y; } minimum, maximum;
    double halfWidth = extent[0] * 0.5;
    minimum.x = static_cast<float>(position->x - halfWidth);
    double halfHeight = extent[1] * 0.5;
    minimum.y = static_cast<float>(position->y - halfHeight);
    maximum.x = static_cast<float>(position->x + halfWidth);
    maximum.y = static_cast<float>(position->y + halfHeight);
    if (!(maximum.x < owner->minimum.x || maximum.y < owner->minimum.y ||
        owner->maximum.x < minimum.x || owner->maximum.y < minimum.y))
    {
        SecondaryGameplayHudView *hud =
            reinterpret_cast<SecondaryGameplayHudView *>(g_SecondaryActorHud);
        if ((!hud || !hud->dialogue) && owner->mode != 2 &&
            owner->mode != 4 && owner->mode != 3 && !(owner->flags & 2))
        {
            if (owner->statusTime.current <= 0)
                BeginSecondaryCollision(reinterpret_cast<SecondaryCollisionReferencesView *>(owner));
            return 1;
        }
    }
    else
    {
        minimum.x = static_cast<float>(position->x - 24.0);
        minimum.y = static_cast<float>(position->y - 24.0);
        maximum.x = static_cast<float>(position->x + 24.0);
        maximum.y = static_cast<float>(position->y + 24.0);
        if (!(maximum.x < owner->minimum.x || maximum.y < owner->minimum.y ||
            owner->maximum.x < minimum.x || owner->maximum.y < minimum.y)) return 2;
    }
    return 0;
}
