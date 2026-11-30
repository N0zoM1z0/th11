#include "HintParsing.hpp"
#include <string.h>

extern "C" int __stdcall HintParsingProbe(const HintNameValue *table, int count,
    const char *name, char *cursor, int *remaining, char *output,
    char *key, char *value, int numericValue)
{
    int result = LookupHintNameValue(table, count, name);
    ReadHintTextLine(cursor, remaining, output);
    SplitHintTextLine(output, key, value);
    const char *matched = LookupHintValueName(table, count, numericValue);
    return result + static_cast<int>(strlen(TrimHintText(key))) +
        (matched ? static_cast<int>(strlen(matched)) : 0);
}
