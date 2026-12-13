#include "RuntimeSessionInitialization.hpp"
#include "MainRuntime.hpp"
#include "Chain.hpp"
#include "ChainRegistration.hpp"
#include "RuntimeUpdate.hpp"
#include <new>

int __fastcall BeginRuntimeDrawing(MainRuntimeView *self);
int __cdecl BindRuntimeSecondarySurface();
int __cdecl BindRuntimePrimarySurface();
int __cdecl BindRuntimeBackBuffer();
int __cdecl ResetRuntimeCameraOffset();
int __cdecl CompositeRuntimePrimarySurface();
int __cdecl CompositeRuntimeSecondarySurface();
int __cdecl CompositeRuntimeOverlay();
int __cdecl InitializeRuntimeSessionResources();

namespace
{
struct RuntimeSessionSceneView
{
    unsigned char unknown000[0x554];
    int current, next, previous, unknown560;
};
struct RuntimeSessionChainElement : ChainElement
{
    RuntimeSessionChainElement()
    {
        flags &= ~1u;
        auxiliaryCallback = unknown0c = callback = 0;
        priority = 0;
        link.element = this;
        link.previous = link.next = 0;
    }
};
__forceinline void ConfigureSessionElement(ChainElement *element, ChainCallback callback)
{
    element->flags |= 3;
    element->SetCallback(callback);
}
__forceinline void AddSessionDrawing(ChainCallback callback, int priority)
{
    RuntimeSessionChainElement *element = new RuntimeSessionChainElement;
    ConfigureSessionElement(element, callback);
    element->context = &g_MainRuntime;
    AddToDrawChain(element, priority);
}
}

int __cdecl InitializeRuntimeSession()
{
    RuntimeSessionSceneView &scene = *reinterpret_cast<RuntimeSessionSceneView *>(&g_MainRuntime);
    scene.current = -2;
    scene.next = 0;
    scene.unknown560 = 0;
    RuntimeSessionChainElement *update = new RuntimeSessionChainElement;
    update->callback = reinterpret_cast<ChainCallback>(UpdateRuntimeFrame);
    update->auxiliaryCallback = 0;
    update->context = &g_MainRuntime;
    update->flags |= 3;
    update->unknown0c = reinterpret_cast<ChainCallback>(InitializeRuntimeSessionResources);
    int result = AddToUpdateChain(update, 1);
    if (result) return result;
    AddSessionDrawing(reinterpret_cast<ChainCallback>(BeginRuntimeDrawing), 1);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(BindRuntimeSecondarySurface), 11);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(CompositeRuntimePrimarySurface), 13);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(BindRuntimePrimarySurface), 35);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(CompositeRuntimeSecondarySurface), 37);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(BindRuntimeBackBuffer), 46);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(CompositeRuntimeOverlay), 47);
    AddSessionDrawing(reinterpret_cast<ChainCallback>(ResetRuntimeCameraOffset), 68);
    return 0;
}
