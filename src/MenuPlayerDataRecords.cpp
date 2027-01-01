#include "MenuPlayerData.hpp"
#include "FormattedTextureText.hpp"
#include "SecondaryActorRuntime.hpp"
#include <string.h>

namespace
{
// Saved statistics: an eight-byte header and seven 0x68d4-byte groups (six
// characters and their total), each ending in the 175 spell-card histories.
struct SpellHistory
{
    char name[0x80];
    int captures, attempts;
    unsigned char unknown088[8];
};
struct SpellHistoryGroup
{
    unsigned char unknown000[0x664];
    SpellHistory spells[175];
};
struct SpellStatistics
{
    unsigned char unknown000[8];
    SpellHistoryGroup groups[7];
};
__forceinline const SpellStatistics &Statistics()
{
    return *reinterpret_cast<const SpellStatistics *>(g_SecondaryGameplayStatistics);
}
__forceinline const SpellHistoryGroup *HistoryGroup(int character)
{
    return &Statistics().groups[character];
}
}

int __stdcall RefreshMenuPlayerDataRecords(MenuControllerView *self)
{
    MenuPlayerDataView *data = reinterpret_cast<MenuPlayerDataView *>(self);
    int spell = 0, skipped = 0;
    while (skipped < data->recordPage.current * 10 - 10)
    {
        if (g_MenuSpellDifficulties[spell] == data->difficulty.current) ++skipped;
        ++spell;
    }
    data->displayedRows = 0;
    int row = 0;
    char name[168];
    for (; row < 10; ++row)
    {
        while (spell < 175 && g_MenuSpellDifficulties[spell] != data->difficulty.current)
            ++spell;
        if (spell >= 175) break;
        if (HistoryGroup(6)->spells[spell].attempts)
        {
            strcpy(name, HistoryGroup(6)->spells[spell].name);
            const int &initialLength = static_cast<int>(strlen(name));
            int length = initialLength;
            if (length < 42)
            {
                int padding = 42 - length;
                memset(name + length, ' ', padding);
                length += padding;
            }
            const SpellHistoryGroup *group = HistoryGroup(data->character.current);
            const SpellHistory &history = group->spells[spell];
            name[length] = 0;
            AnimationVmView *vm = FindMenuPlayerDataVm(
                reinterpret_cast<BoundVmListsView *>(g_RenderBatch), data->rowVmIds[row].value);
            if (!vm) data->rowVmIds[row] = AnimationVmId(0);
            FormatCenteredTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                history.captures ? 0x00ffff80 : 0x00efefef, 0, 0, 0,
                "No.%3d %s %4d/%4d", spell + 1, name, group->spells[spell].captures,
                group->spells[spell].attempts);
            ++spell;
        }
        else
        {
            const SpellHistoryGroup *group = HistoryGroup(data->character.current);
            AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, data->rowVmIds[row]);
            if (!vm) data->rowVmIds[row] = AnimationVmId(0);
            FormatCenteredTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                0x808080, 0, 0, 0, g_MenuPlayerDataHiddenRowFormat,
                spell + 1, group->spells[spell].captures, group->spells[spell].attempts);
            ++spell;
        }
        ++data->displayedRows;
    }
    for (; row < 10; ++row)
    {
        AnimationVmView *vm = FindMenuPlayerDataVm(
            reinterpret_cast<BoundVmListsView *>(g_RenderBatch), data->rowVmIds[row].value);
        if (!vm) data->rowVmIds[row] = AnimationVmId(0);
        FormatCenteredTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
            0xffffffff, 0, 0, 0, " ");
    }
    return 0;
}
