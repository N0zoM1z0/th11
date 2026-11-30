#pragma once

#include "MainRuntime.hpp"
#include <d3d9.h>

HRESULT __stdcall EnableRuntimeDepthWrite(MainRuntimeView *self);
HRESULT __stdcall DisableRuntimeDepthWrite(MainRuntimeView *self);
HRESULT __stdcall SetRuntimeRenderState(MainRuntimeView *self, D3DRENDERSTATETYPE state, DWORD value);
void __stdcall StopMainRuntimeThread(MainRuntimeView *self);
void __stdcall InitializeRuntimeCriticalSections(MainRuntimeView *self);
void __stdcall DeleteRuntimeCriticalSections(MainRuntimeView *self);
