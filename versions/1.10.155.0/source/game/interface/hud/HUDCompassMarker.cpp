#include <math.h>
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcompassmarker.h"
#include "game/interface/hud/hudmarkerdata.h"

extern SettingT<INISettingCollection> fCompassViewAngleMultiplier;

SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);

HUDCompassMarkerBase::HUDCompassMarkerBase(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit) :
                                           BSGFxShaderFXTarget(arParentObject, arObjectInit), bShowHUDWarningColor(false) {
    SetToHUDColor(false);
}

void HUDCompassMarkerBase::UpdateCompassMarkerDisplay(float afCompassRadius, float afCompassDirection, float afCompassViewAngle) {
    bool bvisible = false;
    float markerX = 0.0f;
    if (CanBeVisible()) {
        float fdiffAngle = afCompassDirection - QHeading();
        float afValue = fdiffAngle;
        float afMin = -DEG_180;
        BSWrap(afValue, afMin, DEG_180);
        fdiffAngle = afValue;
        float fAbsAngle = fdiffAngle < 0.0f ? -fdiffAngle : fdiffAngle;
        if (fAbsAngle < afCompassViewAngle) {
            float afInMin = -afCompassViewAngle;
            markerX = (fdiffAngle - afInMin) / (afCompassViewAngle - afInMin) * (-afCompassRadius - afCompassRadius) + afCompassRadius;
            bvisible = true;
        } else if (CanStickToSides()) {
            markerX = fdiffAngle > 0.0f ? -afCompassRadius : afCompassRadius;
            bvisible = true;
        } else if (!IsDirectionMarker() && fAbsAngle < afCompassViewAngle * fCompassViewAngleMultiplier.uValue.f) {
            float fValue = -afCompassViewAngle;
            markerX = (fdiffAngle - fValue) / (afCompassViewAngle - fValue) * (-afCompassRadius - afCompassRadius) + afCompassRadius;
            bvisible = true;
        }
    }
    BSGFxDisplayObjectScopedUpdate displayInfo(*this);
    displayInfo.SetVisible(bvisible);
    if (bvisible)
        displayInfo.SetX(markerX);
}

void HUDCompassMarkerBase::SetCompassMarkerColor() {
    SetToHUDColor(bShowHUDWarningColor);
}

HUDCompassDirectionMarker::HUDCompassDirectionMarker(BSGFxDisplayObject &arParentObject, float afDirection, const char *apLocalizationString)
    : HUDCompassMarkerBase(arParentObject, DisplayObjectInit("DirectionMarkerWidget")), Direction_tf(GetMember("Direction_tf")), fHeading(afDirection) {
    Direction_tf.SetMemberString("autoSize", "center");
    Direction_tf.SetText(apLocalizationString);
}

HUDCompassMarker::HUDCompassMarker(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit)
    : HUDCompassMarkerBase(arParentObject, arObjectInit), MarkerDistanceSqr(0.0f), eMapMarkerType(MARKER_COUNT_TOTAL) {}

void HUDCompassMarker::SetCompassMarkerDataInvalid() {
    CompassMarkerData.eMarkerIconType = MIT_MARKER_INVALID;
}
