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
    AnimationSpriteView *spriteData = text->sprite;
    text->uv[0].u = text->uv[2].u = text->sprite->u0;
    text->uv[1].u = text->uv[3].u = spriteData->u1;
    text->uv[0].v = text->uv[1].v = text->sprite->v0;
    text->uv[2].v = text->uv[3].v = spriteData->v1;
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
    volatile int cameraMode = 1;
    for (volatile int row = 0; row < manager->stringCount; ++row)
    {
        const AsciiStringRecord *recordBase = &manager->strings[row];
        float advance = 7.0f;
        if (recordBase->unknown128 != static_cast<unsigned int>(mode))
            continue;
        const CameraVector * volatile position =
            reinterpret_cast<const CameraVector *>(recordBase->position);
        reinterpret_cast<AnimationVmView &>(manager->textVm).position = *position;
        AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(&manager->textVm);
        AsciiDrawingVmView *text = reinterpret_cast<AsciiDrawingVmView *>(vm);
        text->flags |= 8;
        text->scaleX = recordBase->scale[0];
        text->scaleY = recordBase->scale[1];
        float lineHeight;
        if (recordBase->unknown120 == 1)
        {
            text->flags &= ~0x80000000u;
            advance *= recordBase->scale[0];
            lineHeight = 9.0f;
        }
        else if (recordBase->unknown120 == 2)
        {
            text->flags &= ~0x80000000u;
            advance *= recordBase->scale[0];
            lineHeight = 10.0f;
        }
        else if (recordBase->unknown120 == 3)
        {
            text->flags &= ~0x80000000u;
            advance = static_cast<float>(recordBase->scale[0] * 12.0);
            lineHeight = 16.0f;
        }
        else
        {
            if (recordBase->scale[0] == 1.0f)
                text->flags &= ~0x80000000u;
            else
                text->flags |= 0x80000000u;
            advance = static_cast<float>(static_cast<int>(manager->drawMode)) * recordBase->scale[0];
            lineHeight = 14.0f;
        }
        const unsigned char * volatile character =
            reinterpret_cast<const unsigned char *>(recordBase->text);
        if (cameraMode != static_cast<int>(recordBase->unknown11c))
        {
            const AsciiStringRecord * volatile savedRecord = recordBase;
            cameraMode = recordBase->unknown11c;
            FlushRenderBatch(g_RenderBatch);
            if (cameraMode)
                ApplyAlternateAsciiCamera();
            else
                ApplyNormalAsciiCamera();
            recordBase = savedRecord;
        }
        for (; *character; ++character)
        {
            unsigned char glyph = *character;
            if (glyph == '\n')
            {
                text->position.y += recordBase->scale[1] * lineHeight;
                text->position.x = position->x;
                continue;
            }
            if (glyph == ' ')
            {
                text->position.x += advance;
                continue;
            }
            register unsigned int spriteIndex;
            switch (recordBase->unknown120)
            {
            case 0:
                spriteIndex = static_cast<unsigned int>(glyph) - 0x20;
                SetAsciiGlyphSpriteUvInline(text, &manager->animation->sprites[spriteIndex]);
                break;
            case 1:
                spriteIndex = static_cast<unsigned int>(glyph) + 0x42;
                SetAsciiGlyphSpriteUvInline(text, &manager->animation->sprites[spriteIndex]);
                break;
            case 2:
                advance = static_cast<float>(recordBase->scale[0] * 7.0);
                if (glyph == '/') spriteIndex = 237;
                else if (glyph == '+') spriteIndex = 238;
                else if (glyph == '-') spriteIndex = 239;
                else if (glyph == '*') spriteIndex = 240;
                else if (glyph == '%') spriteIndex = 241;
                else if (glyph == '$') spriteIndex = 260;
                else if (glyph == '.')
                {
                    SetAnimationSpriteUv(vm, &manager->animation->sprites[242]);
                    advance = static_cast<float>(recordBase->scale[0] * 4.0);
                    break;
                }
                else spriteIndex = static_cast<unsigned int>(glyph) + 0xb3;
                SetAnimationSpriteUv(vm, &manager->animation->sprites[spriteIndex]);
                break;
            case 3:
                if (glyph == '/') spriteIndex = 253;
                else if (glyph == '.') spriteIndex = 254;
                else if (glyph == 's') spriteIndex = 255;
                else spriteIndex = static_cast<unsigned int>(glyph) + 0xc3;
                SetAnimationSpriteUv(vm, &manager->animation->sprites[spriteIndex]);
                break;
            }
            text->flags |= 8;
            text->width = text->sprite->width;
            text->height = text->sprite->height;
            if (recordBase->unknown124)
            {
                text->color.value = recordBase->color & 0xff000000;
                text->position.x = static_cast<float>(text->position.x + 2.0);
                text->color.bytes.alpha = static_cast<unsigned char>(recordBase->color >> 25);
                text->position.y = static_cast<float>(text->position.y + 2.0);
                DrawAsciiGlyph(vm);
                text->position.x = static_cast<float>(text->position.x - 2.0);
                text->position.y = static_cast<float>(text->position.y - 2.0);
            }
            text->color.value = recordBase->color;
            DrawAsciiGlyph(vm);
            text->position.x += advance;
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
