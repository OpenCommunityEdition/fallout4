#include "bscore/bsassert.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/hud/xpchangedata.h"
#include "shared/extradata/mapmarkerdata.h"

namespace HUDCRC32 { extern BSFixedString HDT_LOCATION_DISCOVERED; }
#undef BS_FILE
#define BS_FILE "Interface\\HUD\\HUDNotificationEvents.cpp"

ExperienceMeterDisplayData::ExperienceMeterDisplayData(unsigned int aXPAmount, float aProgressPecent, bool aShowLevelUp, bool aSyncedXP) :
                                                       XPAmount(aXPAmount), ProgressPercent(aProgressPecent), ShowLevelUp(aShowLevelUp),
                                                       SyncedXP(aSyncedXP) {}

float ExperienceModelData::ConvertProgressToExperience(float aProgress) const {
    BSASSERT(62, 0.0f < PointsInThisLevel, "PointsInThisLevel > 0.f");
    return aProgress * PointsInThisLevel + CurrentLevelThreshhold - ChangeData.InitialExperiencePoints;
}

HUDNotificationEvent::HUDNotificationEvent(const MapMarkerData &arMarkerData,
    const XPChangeData &arXPChange) : MessageType(HUDCRC32::HDT_LOCATION_DISCOVERED), MessageTitle(arMarkerData.GetLocationName()),
    pQuest(0), pObjective(0), pMarkerData(&arMarkerData), XPChange(arXPChange), SuppressNotification(MessageTitle.QEmpty()) {
}
