// Non-runnable producer; keep each cipher input independent.
#include "ByteCipher.hpp"
extern "C" unsigned char *__stdcall PbgCipherInputProbe(unsigned char *data,
    int size, unsigned char key, unsigned char step, int block, int limit)
{
    return ScatterXorBlocks(data, size, key, step, block, limit);
}
