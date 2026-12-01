#pragma once
#include "ReplayFileBrowserLifetime.hpp"
#include "AnimationVm.hpp"

struct NumericPopupSlotView
{
    unsigned char digits[12];
    CameraVector position;
    unsigned int color;
    StageTimerView time;
    unsigned char unknown030[8];
    unsigned char active, digitCount;
    unsigned char unknown03a[6];
};
struct NumericPopupManagerView
{
    unsigned int flags, unknown004;
    ChainElement *update, *draw;
    AnimationDocumentView *animation;
    int nextSlot;
    AnimationVmView vm;
    NumericPopupSlotView slots[13];
};
typedef char NumericPopupSlotSize[(sizeof(NumericPopupSlotView) == 0x40) ? 1 : -1];
typedef char NumericPopupSlotOffset[(offsetof(NumericPopupManagerView, slots) == 0x44c) ? 1 : -1];
typedef char NumericPopupManagerSize[(sizeof(NumericPopupManagerView) == 0x78c) ? 1 : -1];


void __stdcall ShowSmallScorePopup(int value, const CameraVector *position, unsigned int color);
int __stdcall UpdateSmallScorePopups(NumericPopupManagerView *self);
int __stdcall DrawSmallScorePopups(NumericPopupManagerView *self);
int __fastcall ReplayFileBrowserUpdateCallback(ReplayFileBrowserView *self);
int __fastcall ReplayFileBrowserDrawCallback(ReplayFileBrowserView *self);
