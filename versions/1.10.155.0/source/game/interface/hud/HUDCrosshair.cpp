#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudcrosshair.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);

void HUDCrosshair::SetMenuVisibleRect(const NiPoint2 &arTopLeft, const NiPoint2 &arBottomRight) {
    TopLeft = arTopLeft;
    BottomRight = arBottomRight;
}

float HUDCrosshair::ConvertScreenToMenuPixels(float afScreenPixelCoord) {
    return afScreenPixelCoord / fScreenWidth * (BottomRight.x - TopLeft.x - TopLeft.x) + TopLeft.x;
}
