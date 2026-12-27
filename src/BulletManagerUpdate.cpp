#include "BulletUpdate.hpp"
#include "GameInf.hpp"

namespace
{
__forceinline void AdvanceBulletTime(StageTimerView &time)
{
    int previous = time.current;
    time.previous = previous;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        time.current = static_cast<int>(static_cast<unsigned int>(previous) + 1u);
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        const float scale = *time.scale;
        time.fraction = scale + time.fraction;
        time.current = static_cast<int>(time.fraction);
    }
}
}

// 0x408D00: rebuild the six draw chains from the 2,000 ordinary records.
int BulletUpdateManagerView::Update()
{
    activeCount = 0;
    heads[0] = heads[1] = heads[2] = heads[3] = heads[4] = heads[5] = 0;
    tails[0] = tails[1] = tails[2] = tails[3] = tails[4] = tails[5] = 0;
    BulletUpdateRecordView *bullet = records;
    for (int index = 0; index < 2000; ++bullet, ++index)
    {
        if (!bullet->state) continue;
        GameInf *game = g_Game;
        if (!game || !game->freezeTime || !game->flag10)
        {
            if (UpdateBulletRecord(bullet)) continue;
        }
        int layer = bullet->drawLayer;
        if (heads[layer])
            tails[layer]->nextDraw = bullet;
        else
            heads[layer] = bullet;
        tails[bullet->drawLayer] = bullet;
        bullet->nextDraw = 0;
        ++activeCount;
        AdvanceBulletTime(bullet->clearTime);
    }
    return 1;
}

// 0x408EC0..0x408EE7; 0x408EDE is an interior block, not a second function.
int __fastcall BulletManagerUpdateCallback(BulletInf *self)
{
    GameInf *game = g_Game;
    if (game && (game->flag0 | game->flag2)) return 1;
    return reinterpret_cast<BulletUpdateManagerView *>(self)->Update();
}
