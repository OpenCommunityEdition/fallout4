#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b42880
// LooksMenu::MoveHead   looksmenu.cpp:2515
namespace f4m_140b42890 {
extern float LooksMenuUtils_HeadTrackYaw;
extern float LooksMenuUtils_HeadTrackPitch;
extern float DAT_14377e2f0;
extern float DAT_14377e2c0;
extern float DAT_14377e308;
extern float DAT_14377e2d8;

void LooksMenu_UpdateLookTarget();

void LooksMenu_MoveHead(void* self, float dx, float dy)
{
    float x = LooksMenuUtils_HeadTrackYaw - dx;
    float y = LooksMenuUtils_HeadTrackPitch + dy;
    LooksMenuUtils_HeadTrackYaw = x;
    LooksMenuUtils_HeadTrackPitch = y;
    if (x > DAT_14377e2f0)
        LooksMenuUtils_HeadTrackYaw = DAT_14377e2f0;
    else if (x < DAT_14377e2c0)
        LooksMenuUtils_HeadTrackYaw = DAT_14377e2c0;
    if (y > DAT_14377e308)
        LooksMenuUtils_HeadTrackPitch = DAT_14377e308;
    else if (y < DAT_14377e2d8)
        LooksMenuUtils_HeadTrackPitch = DAT_14377e2d8;
    LooksMenu_UpdateLookTarget();
}
}   // namespace f4m_140b42890
