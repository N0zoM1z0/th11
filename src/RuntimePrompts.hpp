#pragma once

#include "MainRuntime.hpp"
#include "Camera.hpp"
#include "AnimationVmId.hpp"

extern AnimationVmId g_RuntimePromptAnimations[3];
extern int g_RuntimePromptFlag;

void __stdcall BeginRuntimePrompt(MainRuntimeView *self, const CameraVector *position);
void __stdcall BeginRuntimePromptAlternate(MainRuntimeView *self, const CameraVector *position);
void __stdcall DismissRuntimePrompt(MainRuntimeView *self);
void __stdcall CompleteRuntimePrompt(MainRuntimeView *self);
