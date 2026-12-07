#include "AsciiDrawing.hpp"
#include "MainRuntime.hpp"

struct AnimationVmDrawRendererView : RenderBatchView
{
    int DrawAnimationVm(AnimationVmView *vm, unsigned char flags);
};

namespace
{
struct AsciiDrawingVmView
{
    unsigned char unknown000[0x3c];
    float scaleX, scaleY;
    unsigned char unknown044[0x4c - 0x44];
    float width, height;
    unsigned char unknown054[0x70 - 0x54];
    struct { float u, v; } uv[4];
    unsigned char unknown090[0x374 - 0x90];
    union
    {
        unsigned int value;
        struct { unsigned char blue, green, red, alpha; } bytes;
    } color;
    unsigned char unknown378[0x3ac - 0x378];
    AnimationSpriteView *sprite;
    unsigned char unknown3b0[0x3dc - 0x3b0];
    CameraVector position;
    unsigned char unknown3e8[0x404 - 0x3e8];
    unsigned int flags;
};

struct AsciiCameraRuntimeView
{
    unsigned char unknown000[0x204];
    PerspectiveCameraView alternateCamera;
    unsigned char unknown2f4[0x31c - 0x2f4];
    PerspectiveCameraView normalCamera;
    unsigned char unknown40c[0x54c - 0x40c];
    PerspectiveCameraView *currentCamera;
    unsigned int cameraMode;
};

typedef char AsciiDrawColorOffset[(offsetof(AsciiDrawingVmView, color) == 0x374) ? 1 : -1];
typedef char AsciiDrawSpriteOffset[(offsetof(AsciiDrawingVmView, sprite) == 0x3ac) ? 1 : -1];
typedef char AsciiDrawUvOffset[(offsetof(AsciiDrawingVmView, uv) == 0x70) ? 1 : -1];
typedef char AsciiDrawPositionOffset[(offsetof(AsciiDrawingVmView, position) == 0x3dc) ? 1 : -1];
typedef char AsciiDrawFlagsOffset[(offsetof(AsciiDrawingVmView, flags) == 0x404) ? 1 : -1];
typedef char AsciiCameraCurrentOffset[(offsetof(AsciiCameraRuntimeView, currentCamera) == 0x54c) ? 1 : -1];

__forceinline void ApplyNormalAsciiCamera()
{
    AsciiCameraRuntimeView *runtime = reinterpret_cast<AsciiCameraRuntimeView *>(&g_MainRuntime);
    runtime->currentCamera = &runtime->normalCamera;
    ApplyPerspectiveCamera(&runtime->normalCamera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime->currentCamera->viewport);
    runtime->cameraMode = 1;
}

__forceinline void ApplyAlternateAsciiCamera()
{
    AsciiCameraRuntimeView *runtime = reinterpret_cast<AsciiCameraRuntimeView *>(&g_MainRuntime);
    runtime->currentCamera = &runtime->alternateCamera;
    ApplyPerspectiveCamera(&runtime->alternateCamera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime->currentCamera->viewport);
    runtime->cameraMode = 0;
}

__forceinline void SetAsciiGlyphSpriteUvInline(AsciiDrawingVmView *text,
    AnimationSpriteView *sprite)
{
    text->sprite = sprite;
    text->uv[0].u = text->uv[2].u = sprite->u0;
    text->uv[1].u = text->uv[3].u = sprite->u1;
    text->uv[0].v = text->uv[1].v = sprite->v0;
    text->uv[2].v = text->uv[3].v = sprite->v1;
}

__forceinline void DrawAsciiGlyph(AnimationVmView *vm)
{
    BuildAnimationVmQuad(vm, reinterpret_cast<CameraVector *>(&g_AnimationQuad[0].x),
        reinterpret_cast<CameraVector *>(&g_AnimationQuad[1].x),
        reinterpret_cast<CameraVector *>(&g_AnimationQuad[2].x),
        reinterpret_cast<CameraVector *>(&g_AnimationQuad[3].x));
    reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch)->DrawAnimationVm(vm, 1);
}
}

int __stdcall DrawAsciiManager(AsciiManagerObject *input, int mode)
{
    register AsciiManagerObject *manager = input;
    reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value =
        (reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value & ~0x280000u) | 0x140001;
    int cameraMode = 1;
    register unsigned int channel = static_cast<unsigned int>(mode);
    register const unsigned char *positionCursor =
        reinterpret_cast<const unsigned char *>(&manager->strings[0].position);
    for (int row = 0; row < manager->stringCount;
         positionCursor = reinterpret_cast<const unsigned char *>(&manager->strings[row].position) +
                              sizeof(AsciiStringRecord),
         ++row)
    {
        register const AsciiStringRecord &record = manager->strings[row];
        float advance = 7.0f;
        if (record.unknown128 != channel)
            continue;
        reinterpret_cast<AnimationVmView &>(manager->textVm).position =
            *reinterpret_cast<const CameraVector *>(positionCursor);
        AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(&manager->textVm);
        AsciiDrawingVmView *text = reinterpret_cast<AsciiDrawingVmView *>(vm);
        float scaleY = reinterpret_cast<const float *>(positionCursor)[5];
        text->scaleX = reinterpret_cast<const float *>(positionCursor)[4];
        reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value |= 8;
        text->scaleY = scaleY;
        const unsigned char *character = reinterpret_cast<const unsigned char *>(&record);
        float lineHeight;
        switch (record.unknown120)
        {
        case 1:
            reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value &= ~0x80000000u;
            advance *= reinterpret_cast<const float *>(positionCursor)[4];
            lineHeight = 9.0f;
            break;
        case 2:
            reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value &= ~0x80000000u;
            advance *= reinterpret_cast<const float *>(positionCursor)[4];
            lineHeight = 10.0f;
            break;
        case 3:
            reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value &= ~0x80000000u;
            advance = static_cast<float>(reinterpret_cast<const float *>(positionCursor)[4] * 12.0);
            lineHeight = 16.0f;
            break;
        default:
            if (record.scale[0] == 1.0f)
                reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value &= ~0x80000000u;
            else
                reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value |= 0x80000000u;
            advance = static_cast<float>(static_cast<int>(manager->drawMode)) * reinterpret_cast<const float *>(positionCursor)[4];
            lineHeight = 14.0f;
            break;
        }
        if (cameraMode != static_cast<int>(record.unknown11c))
        {
            cameraMode = record.unknown11c;
            FlushRenderBatch(g_RenderBatch);
            if (cameraMode)
                ApplyAlternateAsciiCamera();
            else
                ApplyNormalAsciiCamera();
        }
        for (; *character; ++character)
        {
            unsigned char glyph = *character;
            if (glyph == '\n')
            {
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.y += record.scale[1] * lineHeight;
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.x = record.position.x;
                continue;
            }
            if (glyph == ' ')
            {
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.x += advance;
                continue;
            }
            switch (record.unknown120)
            {
            case 0:
                SetAsciiGlyphSpriteUvInline(text,
                    &manager->animation->sprites[static_cast<unsigned int>(glyph) - 0x20]);
                break;
            case 1:
                SetAsciiGlyphSpriteUvInline(text,
                    &manager->animation->sprites[static_cast<unsigned int>(glyph) + 0x42]);
                break;
            case 2:
                advance = static_cast<float>(record.scale[0] * 7.0);
                if (glyph == '/') SetAnimationSpriteUv(vm, &manager->animation->sprites[237]);
                else if (glyph == '+') SetAnimationSpriteUv(vm, &manager->animation->sprites[238]);
                else if (glyph == '-') SetAnimationSpriteUv(vm, &manager->animation->sprites[239]);
                else if (glyph == '*') SetAnimationSpriteUv(vm, &manager->animation->sprites[240]);
                else if (glyph == '%') SetAnimationSpriteUv(vm, &manager->animation->sprites[241]);
                else if (glyph == '$') SetAnimationSpriteUv(vm, &manager->animation->sprites[260]);
                else if (glyph == '.')
                {
                    SetAnimationSpriteUv(vm, &manager->animation->sprites[242]);
                    advance = static_cast<float>(record.scale[0] * 4.0);
                }
                else SetAnimationSpriteUv(vm,
                    &manager->animation->sprites[static_cast<unsigned int>(glyph) + 0xb3]);
                break;
            case 3:
                if (glyph == '/') SetAnimationSpriteUv(vm, &manager->animation->sprites[253]);
                else if (glyph == '.') SetAnimationSpriteUv(vm, &manager->animation->sprites[254]);
                else if (glyph == 's') SetAnimationSpriteUv(vm, &manager->animation->sprites[255]);
                else SetAnimationSpriteUv(vm,
                    &manager->animation->sprites[static_cast<unsigned int>(glyph) + 0xc3]);
                break;
            }
            reinterpret_cast<AnimationVmView &>(manager->textVm).flags.value |= 8;
            text->width = text->sprite->width;
            text->height = text->sprite->height;
            if (record.unknown124)
            {
                text->color.value = record.color & 0xff000000;
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.x = static_cast<float>(reinterpret_cast<AnimationVmView &>(manager->textVm).position.x + 2.0);
                text->color.bytes.alpha = static_cast<unsigned char>(record.color >> 25);
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.y = static_cast<float>(reinterpret_cast<AnimationVmView &>(manager->textVm).position.y + 2.0);
                DrawAsciiGlyph(vm);
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.x = static_cast<float>(reinterpret_cast<AnimationVmView &>(manager->textVm).position.x - 2.0);
                reinterpret_cast<AnimationVmView &>(manager->textVm).position.y = static_cast<float>(reinterpret_cast<AnimationVmView &>(manager->textVm).position.y - 2.0);
            }
            text->color.value = record.color;
            DrawAsciiGlyph(vm);
            reinterpret_cast<AnimationVmView &>(manager->textVm).position.x += advance;
        }
    }
    if (cameraMode)
    {
        FlushRenderBatch(g_RenderBatch);
        ApplyNormalAsciiCamera();
    }
    return 1;
}

int __stdcall DrawAsciiOverlay(AsciiManagerObject *self)
{
    FlushRenderBatch(g_RenderBatch);
    DrawAsciiManager(self, 1);
    FlushRenderBatch(g_RenderBatch);
    ApplyNormalAsciiCamera();
    return 1;
}

