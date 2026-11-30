#include "RuntimeSpellAccessors.hpp"

extern "C" unsigned int __stdcall RuntimeSpellAccessorsProbe(
    const AsciiManagerObject *ascii, AnimationVmView *vm, const void *table,
    const GameInf *game, int index, unsigned char alpha,
    unsigned int style, unsigned int variant)
{
    SetRuntimeSpellAsciiAlpha(alpha);
    SetRuntimeSpellAsciiStyle(style);
    SetRuntimeSpellAsciiVariant(variant);
    unsigned int result = ReadRuntimeSpellProgress();
    result ^= reinterpret_cast<unsigned int>(RuntimeSpellOverlayFile());
    result ^= reinterpret_cast<unsigned int>(RuntimeSpellAsciiDocument(ascii));
    result ^= RuntimeSpellRecordModeIsPlayback();
    result ^= reinterpret_cast<unsigned int>(RuntimeSpellVmColor(vm));
    result ^= ReadRuntimeSpellTableValue(table, index);
    result ^= reinterpret_cast<unsigned int>(RuntimeSpellReplayStage(index));
    return result ^ ReadRuntimeSpellGameMode(game);
}
