#include <stdlib.h>
#include <string.h>
// Complete 47-byte pathname copy; VC9 inlines both standard string operations.
char *__stdcall DuplicatePbgResourcePath(const char *source)
{
    char *copy = static_cast<char *>(malloc(strlen(source) + 1));
    if (copy) strcpy(copy, source);
    return copy;
}
