#pragma once

#include "AsciiLifecycle.hpp"
#include "AnimationVm.hpp"
#include "GameInf.hpp"

int __cdecl ReadRuntimeSpellProgress();
AnimationFileView *__cdecl RuntimeSpellOverlayFile();
AnimationDocumentView *__stdcall RuntimeSpellAsciiDocument(const AsciiManagerObject *ascii);
int __cdecl RuntimeSpellRecordModeIsPlayback();
unsigned int *__stdcall RuntimeSpellVmColor(AnimationVmView *vm);
void __stdcall SetRuntimeSpellAsciiAlpha(unsigned char alpha);
void __stdcall SetRuntimeSpellAsciiStyle(unsigned int style);
void __stdcall SetRuntimeSpellAsciiVariant(unsigned int variant);
unsigned int __stdcall ReadRuntimeSpellTableValue(const void *owner, int index);
void *__stdcall RuntimeSpellReplayStage(int stage);
int __stdcall ReadRuntimeSpellGameMode(const GameInf *game);
