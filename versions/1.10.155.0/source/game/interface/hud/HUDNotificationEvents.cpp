#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/hud/xpchangedata.h"

ExperienceMeterDisplayData::ExperienceMeterDisplayData(unsigned int aXPAmount, float aProgressPecent, bool aShowLevelUp, bool aSyncedXP) :
                                                       XPAmount(aXPAmount), ProgressPercent(aProgressPecent), ShowLevelUp(aShowLevelUp),
                                                       SyncedXP(aSyncedXP) {}

float ExperienceModelData::ConvertProgressToExperience(float aProgress) const {
    return aProgress * PointsInThisLevel + CurrentLevelThreshhold - ChangeData.InitialExperiencePoints;
}
