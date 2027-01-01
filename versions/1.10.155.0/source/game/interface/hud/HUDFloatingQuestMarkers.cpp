#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudfloatingquestmarkers.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/hud/hudmodes.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsHUDModes { const HUDModeInitParams &QFQMModesA(); }
extern SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers;

HUDFloatingQuestMarkers::QuestMarker::QuestMarker(BSGFxDisplayObject &arParentObject,
                                                  const BSGFxDisplayObject::DisplayObjectInit &arObjectInit) :
                                                  BSGFxShaderFXTarget(arParentObject, arObjectInit), bShowHUDWarningColor(false) {
    SetToHUDColor(false);
}

void HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerColor() {
    SetToHUDColor(bShowHUDWarningColor);
}

void HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerDataInvalid() {
    CompassMarkerData.eMarkerIconType = MIT_MARKER_INVALID;
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(*this);
    kGFxDisplayObjectScopedUpdate.SetAlpha(0.0f);
}

HUDFloatingQuestMarkers::HUDFloatingQuestMarkers(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName) :
                                                 HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QFQMModesA()),
                                                 ShowFQMSettingEnabled(bShowFloatingQuestMarkers.Bool()) {
    SetWidgetDisplayEnabled(bShowFloatingQuestMarkers.Bool());
}

void HUDFloatingQuestMarkers::UpdateDisplayObject() {
    if (ShowFQMSettingEnabled != bShowFloatingQuestMarkers.Bool()) {
        ShowFQMSettingEnabled = bShowFloatingQuestMarkers.Bool();
        SetWidgetDisplayEnabled(bShowFloatingQuestMarkers.Bool());
    }
    if (CanBeVisible())
        UpdateFloatingQuestMarkers();
    HUDComponentBase::UpdateDisplayObject();
}
