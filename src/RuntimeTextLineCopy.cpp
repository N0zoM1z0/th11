#include <string.h>

// Copy one line while consuming complete Shift-JIS lead/trail byte pairs.
const unsigned char *__stdcall CopyRuntimeTextLine(const unsigned char *source,
    unsigned char *destination, unsigned int capacity)
{
    memset(destination, 0, capacity);
    unsigned char *output = destination;
    while (*source != '\n' && *source != '\r' && capacity)
    {
        *output++ = *source;
        if ((*source >= 0x81 && *source <= 0x9f) ||
            (*source >= 0xe0 && *source <= 0xfc))
        {
            ++source;
            --capacity;
            *output++ = *source;
        }
        ++source;
        --capacity;
    }
    while (*source == '\n' || *source == '\r')
        ++source;
    return source;
}
