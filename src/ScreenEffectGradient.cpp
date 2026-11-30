#include "ScreenEffectGradient.hpp"
#include "RenderBatch.hpp"
#include "MainRuntime.hpp"
#include "Camera.hpp"
#include <d3d9.h>

namespace
{
struct HudColoredVertex
{
    CameraVector position;
    float rhw;
    unsigned int color;
};
__forceinline CameraVector RectanglePoint(float x, float y)
{
    CameraVector point = { x, y, 0.0f };
    return point;
}
__forceinline unsigned char &RendererByte(unsigned int offset)
{
    return reinterpret_cast<unsigned char *>(g_RenderBatch)[offset];
}
__forceinline unsigned int &RendererWord(unsigned int offset)
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(g_RenderBatch) + offset);
}
}

// 0x448180: the four corner colors remain independent through DrawPrimitiveUP.
void __stdcall DrawHudColoredRectangle(const float *rectangle, unsigned int color0,
    unsigned int color1, unsigned int color2, unsigned int color3)
{
    FlushRenderBatch(g_RenderBatch);
    HudColoredVertex vertices[4];
    vertices[0].position = RectanglePoint(rectangle[0], rectangle[1]);
    vertices[1].position = RectanglePoint(rectangle[2], rectangle[1]);
    vertices[2].position = RectanglePoint(rectangle[0], rectangle[3]);
    vertices[3].position = RectanglePoint(rectangle[2], rectangle[3]);
    for (int i = 3; i >= 0; --i) vertices[i].rhw = 1.0f;
    vertices[0].color = color0;
    vertices[1].color = color1;
    vertices[2].color = color2;
    vertices[3].color = color3;
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(HudColoredVertex));
    RendererByte(0x4355c2) = 0xff;
    RendererWord(0x4355c8) = 0;
    RendererWord(0x4355bc) = 0;
    RendererByte(0x4355c1) = 0xff;
    RendererByte(0x4355c0) = 7;
    RendererByte(0x4355c3) = 0xff;
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
}
