#pragma once

struct HintNameValue
{
    const char *name;
    int value;
};

int __stdcall LookupHintNameValue(const HintNameValue *table, int count,
                                 const char *name);
char *__stdcall ReadHintTextLine(char *cursor, int *remaining, char *output);
void __stdcall SplitHintTextLine(const char *line, char *key, char *value);
char *__stdcall TrimHintText(char *text);

const char *__stdcall LookupHintValueName(const HintNameValue *table, int count,
                                         int value);
