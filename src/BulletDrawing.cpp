#include "BulletDrawing.hpp"
#include "Bullet.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AngleMath.hpp"
#include "GameInf.hpp"

// 0x408E20: draw one of the manager's six linked lists.
int BulletDrawManagerView::DrawLayer(int layer)
{
    BulletDrawRecordView *bullet = layers[layer];
    while (bullet)
    {
        CameraVector &position = bullet->drawPosition;
        position.x = static_cast<float>(bullet->position.x + 32.0 + 192.0);
        position.y = static_cast<float>(bullet->position.y + 16.0);
        position.z = bullet->position.z;
        if (bullet->animationFlags & 0x08000000)
        {
            bullet->animationAngle = AddAngles(bullet->angle, 1.5707964f);
            bullet->animationFlags |= 4;
        }
        reinterpret_cast<ImmediateVmView *>(
            reinterpret_cast<unsigned char *>(bullet) + 8)->DrawByMode(g_RenderBatch);
        bullet = bullet->nextDraw;
    }
    return 1;
}

// 0x408EF0: the draw-chain callback skips all layers while drawing is paused.
int __fastcall BulletManagerDrawCallback(BulletInf *self)
{
    GameInf *game = g_Game;
    if (game && game->flag2) return 1;
    for (int layer = 0; layer < 6; ++layer)
        reinterpret_cast<BulletDrawManagerView *>(self)->DrawLayer(layer);
    return 1;
}
