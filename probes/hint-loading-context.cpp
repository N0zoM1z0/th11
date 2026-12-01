#include "HintLoading.hpp"
#include "HintParsing.hpp"
#include "ResourceFile.hpp"

extern "C" unsigned char *__stdcall ResourceFileProbe(const char *, unsigned int *, int,
                                                       const char *, unsigned int *, int);
extern "C" int __stdcall HintLoadingProbe(HintInf *self, const char *path, int user,
    const HintNameValue *table, int count, const char *name,
    char *cursor, int *remaining, char *line, char *key, char *value, int disk)
{
    int result = LoadHints(self, path, user);
    ResourceFileProbe(path, reinterpret_cast<unsigned int *>(remaining), disk,
        name, reinterpret_cast<unsigned int *>(remaining), user);
    result += LookupHintNameValue(table, count, name);
    ReadHintTextLine(cursor, remaining, line);
    SplitHintTextLine(line, key, value);
    TrimHintText(value);
    FreeHintLists(self);
    return result;
}
