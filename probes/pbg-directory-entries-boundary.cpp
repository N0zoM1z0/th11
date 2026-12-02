// Native directory parsing takes all three arguments on the stack.
// Compile this producer as ordinary COFF; keep the parser itself /GL.
#include "PbgDirectoryEntries.hpp"
extern "C" PbgResourceEntryView *__stdcall PbgDirectoryEntriesBoundary(
    const unsigned char *data, unsigned int count, unsigned int tailOffset)
{
    return ParsePbgDirectoryEntries(data, count, tailOffset);
}
