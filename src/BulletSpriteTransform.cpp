#include "BulletCommands.hpp"

int __fastcall TransformBulletSprite(AnimationVmView *vm, int sprite)
{
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(vm->unknown430);
    int type = *reinterpret_cast<short *>(bullet->unknown8bc + 0x50);
    if (g_BulletTypes[type].sprites[0] >= 0)
    {
        short subtype = *reinterpret_cast<short *>(bullet->unknown8bc + 0x52);
        return g_BulletTypes[type].sprites[sprite + subtype * 3];
    }
    return sprite;
}
