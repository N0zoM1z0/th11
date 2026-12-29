#include "AnimationProjectedQuad.hpp"
#include "PerspectiveCamera.hpp"
#include "MainRuntime.hpp"
#include <math.h>


namespace
{
// Physical animation VM fields used by the billboard-only draw path.
// Original class and TU ownership are not inferred from this local view.
struct BillboardVmView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x3c - 0x30];
    float scaleX, scaleY;
    unsigned char unknown044[0x4c - 0x44];
    float width, height;
    unsigned char unknown054[0x3dc - 0x54];
    CameraVector position, offset, extraOffset;
    unsigned char unknown400[4];
    unsigned int flags;
};
struct BillboardRuntimeView
{
    unsigned char unknown000[0x54c];
    PerspectiveCameraView *camera;
};
typedef char BillboardAngleOffset[(offsetof(BillboardVmView, angle) == 0x2c) ? 1 : -1];
typedef char BillboardPositionOffset[(offsetof(BillboardVmView, position) == 0x3dc) ? 1 : -1];
typedef char BillboardFlagsOffset[(offsetof(BillboardVmView, flags) == 0x404) ? 1 : -1];
typedef char BillboardCameraOffset[(offsetof(BillboardRuntimeView, camera) == 0x54c) ? 1 : -1];
}

// The same body as d3dx9math.inl's D3DXMatrixIdentity.
__forceinline void SetBillboardIdentity(D3DMATRIX &matrix)
{
    matrix._12 = matrix._13 = matrix._14 =
    matrix._21 = matrix._23 = matrix._24 =
    matrix._31 = matrix._32 = matrix._34 =
    matrix._41 = matrix._42 = matrix._43 = 0.0f;
    matrix._11 = matrix._22 = matrix._33 = matrix._44 = 1.0f;
}

// TH11 00450700..00450ACF (976 bytes). A camera-facing billboard uses the
// projected size of one camera-right vector instead of perspective matrix
// scale estimates; this is not the flat/unrotated VM quad path.
int __stdcall BuildBillboardAnimationVmQuad(AnimationVmView *vm)
{
    BillboardVmView *self = reinterpret_cast<BillboardVmView *>(vm);
    float angle = self->angle;
    float sine, cosine;
    // Original inline x87 (TH08's sincos macro form): FSINCOS leaves cosine on top.
    __asm
    {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }

    // Unit world axes with the VM's summed translation. The native code
    // projects an origin with this matrix before constructing any corners.
    CameraVector origin = {0.0f, 0.0f, 0.0f};
    D3DMATRIX world;
    SetBillboardIdentity(world);
    world._41 = self->offset.x + self->position.x + self->extraOffset.x;
    world._42 = self->offset.y + self->position.y + self->extraOffset.y;
    world._43 = self->offset.z + self->position.z + self->extraOffset.z;

    BillboardRuntimeView *runtime = reinterpret_cast<BillboardRuntimeView *>(&g_MainRuntime);
    CameraVector screenCenter;
    D3DXVec3Project(&screenCenter, &origin, &runtime->camera->viewport,
        &runtime->camera->projection, &runtime->camera->view, &world);
    // Unordered (NaN) depth also rejects: native FCOM status checks are
    // positive ordered >=0 and <=1 tests, not an inverted ordered OR.
    if (screenCenter.z < 0.0f || screenCenter.z > 1.0f)
        return -1;

    CameraVector screenRight;
    D3DXVec3Project(&screenRight, &runtime->camera->right, &runtime->camera->viewport,
        &runtime->camera->projection, &runtime->camera->view, &world);
    CameraVector difference = {
        screenRight.x - screenCenter.x,
        screenRight.y - screenCenter.y,
        screenRight.z - screenCenter.z
    };
    // The final horizontal translation reuses the projection's scratch word
    // after both dimensions have consumed the scale.
    union ProjectionScratch
    {
        float distanceSquared;
        float halfScale;
        float centerX;
    } scratch;
    scratch.distanceSquared = difference.x * difference.x +
        difference.y * difference.y + difference.z * difference.z;
    scratch.halfScale = static_cast<float>(AnimationDistanceRoot(scratch.distanceSquared) * 0.5);
    float width = self->width * scratch.halfScale * self->scaleX;
    float height = scratch.halfScale * self->height * self->scaleY;

    scratch.centerX = screenCenter.x;
    float centerY = screenCenter.y;
    g_AnimationQuad[0].z = g_AnimationQuad[1].z = g_AnimationQuad[2].z =
        g_AnimationQuad[3].z = screenCenter.z;
    __asm
    {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }
    float localX[4], localY[4];
    switch ((self->flags >> 18) & 3)
    {
    case 0:
        localX[0] = localX[2] = static_cast<float>(-width * 0.5);
        localX[1] = localX[3] = static_cast<float>( width * 0.5);
        break;
    case 1:
        localX[0] = localX[2] = 0.0f;
        localX[1] = localX[3] = width;
        break;
    case 2:
        localX[0] = localX[2] = -width;
        localX[1] = localX[3] = 0.0f;
        break;
    }
    switch ((self->flags >> 20) & 3)
    {
    case 0:
        localY[0] = localY[1] = static_cast<float>(-height * 0.5);
        localY[2] = localY[3] = static_cast<float>( height * 0.5);
        break;
    case 1:
        localY[0] = localY[1] = 0.0f;
        localY[2] = localY[3] = height;
        break;
    case 2:
        localY[0] = localY[1] = -height;
        localY[2] = localY[3] = 0.0f;
        break;
    }
    // Neither axis has a native case-3 initialization. Keep that lack of a
    // fallback, as in the rotated non-billboard corner builder.
    for (int i = 0; i < 4; ++i)
    {
        g_AnimationQuad[i].x = scratch.centerX +
            (cosine * localX[i] - sine * localY[i]);
        g_AnimationQuad[i].y = centerY +
            (cosine * localY[i] + sine * localX[i]);
    }
    return 0;
}
