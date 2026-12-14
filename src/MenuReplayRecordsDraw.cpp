#include "MenuController.hpp"
#include "AsciiLifecycle.hpp"
#include "AsciiFormatting.hpp"
#include "SecondaryActorRuntime.hpp"
#include <time.h>

extern const char *g_MenuPracticeStageNames[];

namespace
{
template<typename T> __forceinline T &RecordAt(const void *root, unsigned int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(const_cast<void *>(root)) + offset);
}
}

// Complete Japanese 1.00a 0x43F410..0x43F6AD, the ten-entry replay record
// display and summary. Under the original /GL menu dispatcher the receiver
// arrives in EDI rather than via an ordinary external stack ABI.
int __stdcall DrawMenuPage0A(MenuControllerView *self)
{
    switch (self->page.state)
    {
    case 2:
    {
        AsciiManagerObject *ascii = g_AsciiManager;
        float position[3];
        position[0] = 48.0f;
        const int selected = RecordAt<int>(self, 0xfc);
        position[1] = 160.0f;
        ascii->unknown18494 = 1;
        position[2] = 0.0f;
        if (!RecordAt<int>(self, 0x1d4))
        {
            int slot = 1;
            int offset = selected * 0x118;
            unsigned int alpha = 0xff;
            int remaining = 10;
            do
            {
                ascii->color = ((alpha << 8 | alpha) << 8) | 0xff0000ffu;
                const unsigned char *statistics = g_SecondaryGameplayStatistics;
                const unsigned char *record = statistics + self->page.selection.current * 0x68d4u + offset;
                if (RecordAt<__time64_t>(record, 0x28))
                {
                    const struct tm *local = _localtime64(reinterpret_cast<const __time64_t *>(record + 0x28));
                    record = g_SecondaryGameplayStatistics + self->page.selection.current * 0x68d4u + offset;
                    const int stage = static_cast<signed char>(RecordAt<char>(record, 0x1c));
                    AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(g_AsciiManager), position,
                        "%2d  %s  %9ld%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%",
                        slot, reinterpret_cast<const char *>(record + 0x1e), RecordAt<int>(record, 0x18),
                        static_cast<signed char>(RecordAt<char>(record, 0x1d)),
                        local->tm_year + 1900, local->tm_mon + 1,
                        local->tm_mday, local->tm_hour, local->tm_min,
                        g_MenuPracticeStageNames[stage], static_cast<double>(RecordAt<float>(record, 0x30)));
                }
                else
                {
                    // Preserve the captured statistics root in the undated path.
                    record = statistics + self->page.selection.current * 0x68d4u + offset;
                    AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(ascii), position,
                        "%2d  %s  %9ld%d  ----/--/-- --:--  Stage -  ---%%",
                        slot, reinterpret_cast<const char *>(record + 0x1e), RecordAt<int>(record, 0x18),
                        static_cast<signed char>(RecordAt<char>(record, 0x1d)),
                        static_cast<double>(RecordAt<float>(record, 0x30)));
                }
                position[1] = static_cast<float>(position[1] + 18.0);
                ++slot;
                alpha -= 0x10;
                offset += 0x1c;
                ascii = g_AsciiManager;
            } while (--remaining);
        }

        unsigned char *stats = g_SecondaryGameplayStatistics + self->page.selection.current * 0x68d4u;
        position[0] = 328.0f;
        ascii->color = 0xffffffffu;
        position[1] = 378.0f;
        AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(ascii), position, "    %5d", RecordAt<int>(stats, 0x590));

        stats = g_SecondaryGameplayStatistics + self->page.selection.current * 0x68d4u;
        position[1] = 396.0f;
        const int frames = RecordAt<int>(stats, 0x594);
        AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(g_AsciiManager), position, "%3d:%.2d:%.2d",
                          frames / 216000, (frames / 3600) % 60, (frames / 60) % 60);
        stats = g_SecondaryGameplayStatistics + self->page.selection.current * 0x68d4u;
        position[1] = 414.0f;
        AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(g_AsciiManager), position, "    %5d", RecordAt<int>(stats, 0x598 + selected * 4));

        ascii = g_AsciiManager;
        ascii->color = 0xffffffffu;
        ascii->unknown18494 = 0;
        break;
    }
    }
    return 1;
}
