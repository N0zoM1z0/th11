#include "RuntimeSpellAccessors.hpp"
#include "SecondaryReplayState.hpp"

extern int g_StageSpellProgress;
extern AnimationFileView *g_StageSpellOverlayFile;

// 0x40CEF0
int __cdecl ReadRuntimeSpellProgress()
{
    return g_StageSpellProgress;
}

// 0x40CF00
AnimationFileView *__cdecl RuntimeSpellOverlayFile()
{
    return g_StageSpellOverlayFile;
}

// 0x40CF10
AnimationDocumentView *__stdcall RuntimeSpellAsciiDocument(const AsciiManagerObject *ascii)
{
    return ascii->animation;
}

// 0x40CF20
int __cdecl RuntimeSpellRecordModeIsPlayback()
{
    return g_SecondaryReplayCurrent->mode == 1;
}

// 0x40CF30
unsigned int *__stdcall RuntimeSpellVmColor(AnimationVmView *vm)
{
    return &vm->color;
}

// 0x40CF40
void __stdcall SetRuntimeSpellAsciiAlpha(unsigned char alpha)
{
    reinterpret_cast<unsigned char *>(&g_AsciiManager->color)[3] = alpha;
}

// 0x40CF50
void __stdcall SetRuntimeSpellAsciiStyle(unsigned int style)
{
    g_AsciiManager->unknown1849c = style;
}

// 0x40CF60
void __stdcall SetRuntimeSpellAsciiVariant(unsigned int variant)
{
    g_AsciiManager->unknown18498 = variant;
}

// 0x40CF70: read one word from the observed 0x24-byte table records.
unsigned int __stdcall ReadRuntimeSpellTableValue(const void *owner, int index)
{
    return static_cast<const unsigned int *>(owner)[index * 9 + 0x2d];
}

// 0x40CF80
void *__stdcall RuntimeSpellReplayStage(int stage)
{
    return g_SecondaryReplayCurrent->stages[stage];
}

// 0x40CF90
int __stdcall ReadRuntimeSpellGameMode(const GameInf *game)
{
    return game->mode;
}
