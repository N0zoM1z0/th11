// The reviewed virtual ReadWhole slot receives ECX this and returns with RET4.
// Keep the actual body /GL and retain the ordinary caller-visible interface.
#include "PbgLowLevelFile.hpp"
extern "C" void *__stdcall PbgLowLevelReadWholeBoundary(
    PbgLowLevelFileView *file, unsigned int maximumSize)
{
    return file->ReadWhole(maximumSize);
}
