// The native virtual Open slot receives this in ECX and pops two arguments.
// This ordinary-COFF caller preserves that ABI while the real owner stays /GL.
#include "PbgLowLevelFile.hpp"
extern "C" unsigned char __stdcall PbgLowLevelOpenBoundary(
    PbgLowLevelFileView *file, const char *name, const char *mode)
{
    return file->Open(name, mode);
}
