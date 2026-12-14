#include <string.h>

// Advance past the null-terminated resource name and its four-byte record
// alignment. The physical cursor is updated and returned.
char *__stdcall AdvanceRetainedAlignedString(char **cursor)
{
    int length = static_cast<int>(strlen(*cursor)) + 1;
    int remainder = length % 4;
    if (remainder)
        length += 4 - remainder;
    *cursor += length;
    return *cursor;
}

// Sum the first byte of each complete four-byte record, wrapping at 8 bits.
unsigned int __fastcall SumRetainedRecordFirstBytes(const unsigned char *data, int length)
{
    length -= length & 3;
    unsigned int sum = 0;
    for (int i = 0; i < length; i += 4, data += 4)
        sum = static_cast<unsigned char>(sum + *data);
    return sum;
}
