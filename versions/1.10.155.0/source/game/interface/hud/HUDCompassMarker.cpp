#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcompassmarker.h"
#include "game/interface/hud/hudmarkerdata.h"

SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);

HUDCompassMarkerBase::HUDCompassMarkerBase(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit) :
                                           BSGFxShaderFXTarget(arParentObject, arObjectInit), bShowHUDWarningColor(false) {
    SetToHUDColor(false);
}

void HUDCompassMarkerBase::SetCompassMarkerColor() {
    SetToHUDColor(bShowHUDWarningColor);
}

void HUDCompassMarker::SetCompassMarkerDataInvalid() {
    CompassMarkerData.eMarkerIconType = MIT_MARKER_INVALID;
}
