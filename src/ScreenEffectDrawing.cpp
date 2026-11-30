#include "ScreenEffectDrawing.hpp"
#include "SecondaryHudDraw.hpp"
#include "RenderBatch.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

int __fastcall ScreenEffectDraw0(void *context)
{
    float rectangle[4] = { 0.0f, 0.0f, 640.0f, 480.0f };
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    FlushRenderBatch(g_RenderBatch);
    D3DVIEWPORT9 *viewport = reinterpret_cast<D3DVIEWPORT9 *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xdc);
    viewport->X = 0;
    viewport->Y = 0;
    viewport->Width = 640;
    viewport->Height = 480;
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(viewport);
    DrawHudSolidRectangle(rectangle, (self->value018 << 24) | self->color0);
    return 1;
}

int __fastcall ScreenEffectDraw2(void *context)
{
    float rectangle[4] = { 32.0f, 16.0f, 416.0f, 464.0f };
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    DrawHudSolidRectangle(rectangle, (self->value018 << 24) | self->color0);
    return 1;
}

int __fastcall ScreenEffectDraw4(void *context)
{
    float rectangle[4] = { 32.0f, 16.0f, 416.0f, 464.0f };
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    DrawHudSolidRectangle(rectangle, (self->color1 & 0x00ffffff) | (self->value018 << 24));
    return 1;
}

int __fastcall ScreenEffectDraw6(void *context)
{
    float rectangle[4] = { 0.0f, 0.0f, 640.0f, 480.0f };
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    DrawHudSolidRectangle(rectangle, (self->value018 << 24) | self->color0);
    return 1;
}

int __fastcall ScreenEffectDraw7(void *context)
{
    float rectangle[4] = { 32.0f, 16.0f, 416.0f, 464.0f };
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    DrawHudSolidRectangle(rectangle, (self->value018 << 24) | self->color0);
    return 1;
}
