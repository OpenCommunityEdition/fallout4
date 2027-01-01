#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudcrosshair.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

extern SettingT<INIPrefSettingCollection> bCrosshairEnabled;

SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);

namespace nsFlashCrosshair {

const BSFixedStringCS &QCSrequestedState() {
    static BSFixedStringCS requestedStateStr("requestedState");
    return requestedStateStr;
}

const BSFixedStringCS &QCSNone() {
    static BSFixedStringCS NoneStr("None");
    return NoneStr;
}

const BSFixedStringCS &QCSStandard() {
    static BSFixedStringCS StandardStr("Standard");
    return StandardStr;
}

const BSFixedStringCS &QCSActivate() {
    static BSFixedStringCS ActivateStr("Activate");
    return ActivateStr;
}

const BSFixedStringCS &QCSCommand() {
    static BSFixedStringCS CommandStr("Command");
    return CommandStr;
}

const BSFixedStringCS &QCSDot() {
    static BSFixedStringCS DotStr("Dot");
    return DotStr;
}

}  // namespace nsFlashCrosshair

void HUDCrosshair::SetMenuVisibleRect(const NiPoint2 &arTopLeft, const NiPoint2 &arBottomRight) {
    TopLeft = arTopLeft;
    BottomRight = arBottomRight;
}

float HUDCrosshair::ConvertScreenToMenuPixels(float afScreenPixelCoord) {
    return afScreenPixelCoord / fScreenWidth * (BottomRight.x - TopLeft.x - TopLeft.x) + TopLeft.x;
}

void HUDCrosshair::UpdateDisplayObject() {
    if (CrosshairSettingEnabled != bCrosshairEnabled.Bool()) {
        CrosshairSettingEnabled = bCrosshairEnabled.Bool();
        SetWidgetDisplayEnabled(bCrosshairEnabled.Bool());
    }
    BSFixedStringCS kFixedStringCS(CurrentReticleState);
    UpdateCrosshairColor();
    UpdateCrosshairAlpha();
    HUDComponentBase::UpdateDisplayObject();
    UpdateReticleState();
    UpdateSpreadReticleRadius();
}
