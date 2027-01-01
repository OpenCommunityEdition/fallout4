#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcompass.h"
#include "game/interface/hud/hudcompassmarker.h"
#include "game/interface/hud/hudcomponentbase.h"

extern const float DEG_1;
const unsigned int HUDCompassBase::NumDirectionMarkers_SC = 4;
const float HUDCompassBase::CompassBarLineWidth_SC = 2.0f;

const float HUDCompassBase::CompassViewAngle_SC = DEG_1 * 50.0f;
SettingT<INISettingCollection> bCompMarkerLog("bCompMarkerLog:Interface", false);
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);

HUDCompassBase::HUDCompassBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName, const HUDModeInitParams &arInitParams)
    : HUDComponentBase(arFlashObject, apMemberName, arInitParams), CompassBar_mc(GetMember("CompassBar_mc")),
      CompassBGHolder_mc(GetMember("CompassBGHolder_mc")), QuestMask_mc(GetMember("QuestMask_mc")),
      QuestMarkerHolder_mc(GetMember("QuestMarkerHolder_mc")), QuestMarkersA(16), OtherMask_mc(GetMember("OtherMask_mc")),
      OtherMarkerHolder_mc(GetMember("OtherMarkerHolder_mc")), OtherMarkersA(32), DirectionMarkersA(NumDirectionMarkers_SC),
      fCompassRadius((CompassBar_mc.GetMemberFloat("width") - CompassBarLineWidth_SC) * 0.5f), fCompassDirection(0.0f) {
    EnableWidgetDisplay();

    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, 0.0f, "$Compass_North"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_90, "$Compass_East"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_180, "$Compass_South"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_270, "$Compass_West"));
    for (auto &spMarker : DirectionMarkersA)
        ShaderFXObjectsA.Add(spMarker.get());
}

void HUDCompassBase::UpdateDisplayObject() {
    ProcessCompassMarkerFunctor();
    HUDComponentBase::UpdateDisplayObject();
}
