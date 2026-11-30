#include "HintParsing.hpp"
#include <string.h>

// 0x421B40
int __stdcall LookupHintNameValue(const HintNameValue *table, int count,
                                 const char *name)
{
    for (int i = 0; i < count; ++i)
    {
        if (!strcmp(name, table[i].name))
            return table[i].value;
    }
    return 0;
}

// 0x4223B0. A final unterminated line follows a separate, untrimmed path.
char *__stdcall ReadHintTextLine(char *cursor, int *remaining, char *output)
{
    memset(output, 0, 0x1000);
    while (!output[0])
    {
        char *end = strchr(cursor, '\n');
        if (!end)
            end = strchr(cursor, '\r');
        if (!end)
        {
            memcpy(output, cursor, *remaining);
            *remaining = 0;
            break;
        }
        int length = static_cast<int>(end - cursor);
        if (length >= 0xfff)
            length = 0xfff;
        memcpy(output, cursor, length);
        *remaining -= static_cast<int>(end - cursor);
        cursor = end;
        while (*cursor == '\n' || *cursor == '\r')
        {
            ++cursor;
            --*remaining;
        }
        char *comment = strchr(output, '#');
        if (comment)
        {
            memset(comment, 0, 0x1000 - (comment - output));
            *comment = 0;
        }
        TrimHintText(output);
    }
    return cursor;
}

// 0x422490. An absent colon leaves the value buffer untouched.
void __stdcall SplitHintTextLine(const char *line, char *key, char *value)
{
    strcpy(key, line);
    char *colon = strchr(key, ':');
    if (!colon)
    {
        TrimHintText(key);
        return;
    }
    strcpy(value, colon + 1);
    *colon = 0;
    TrimHintText(key);
    TrimHintText(value);
}

// 0x4224E0
char *__stdcall TrimHintText(char *text)
{
    while (*text == ' ' || *text == '\t' || *text == '\n' || *text == '\r')
    {
        int length = static_cast<int>(strlen(text));
        for (int i = 0; i < length; ++i)
            text[i] = text[i + 1];
    }
    for (int i = static_cast<int>(strlen(text)) - 1; i >= 0; --i)
    {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\n' && text[i] != '\r')
            break;
        text[i] = 0;
    }
    return text;
}

// 0x421BA0, the reverse name/value lookup with no observed incoming reference.
const char *__stdcall LookupHintValueName(const HintNameValue *table, int count,
                                         int value)
{
    for (int i = 0; i < count; ++i)
    {
        if (table[i].value == value)
            return table[i].name;
    }
    return 0;
}
