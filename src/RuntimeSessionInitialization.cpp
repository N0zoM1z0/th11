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
__forceinline RuntimeSessionChainElement *CreateSessionElement(ChainCallback callback)
{
    RuntimeSessionChainElement *element = new RuntimeSessionChainElement;
    element->context = &g_MainRuntime;
    element->flags |= 3;
    element->callback = callback;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    return element;
}
__forceinline void AddSessionDrawing(ChainCallback callback, int priority)
{
    AddToDrawChain(CreateSessionElement(callback), priority);
}
}

int __cdecl InitializeRuntimeSession()
{
    RuntimeSessionSceneView &scene = *reinterpret_cast<RuntimeSessionSceneView *>(&g_MainRuntime);
    scene.current = -2;
    scene.next = 0;
    scene.unknown560 = 0;
    RuntimeSessionChainElement *update = CreateSessionElement(reinterpret_cast<ChainCallback>(UpdateRuntimeFrame));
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
