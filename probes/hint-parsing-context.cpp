#include "HintParsing.hpp"
#include <string.h>

extern "C" int __stdcall HintParsingProbe(const HintNameValue *table, int count,
    const char *name, char *cursor, int *remaining, char *output,
    char *key, char *value)
{
    int result = LookupHintNameValue(table, count, name);
    ReadHintTextLine(cursor, remaining, output);
    SplitHintTextLine(output, key, value);
    return result + static_cast<int>(strlen(TrimHintText(key)));
}
