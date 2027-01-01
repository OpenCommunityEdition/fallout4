#include "game/interface/hud/xpchangedata.h"

XPChangeData::XPChangeData(unsigned int aPlayerLevel, float aIntialExperiencePoints, float aExperiencePointsAdded, bool aSyncedXP) :
                           PlayerLevel(aPlayerLevel), InitialExperiencePoints(aIntialExperiencePoints),
                           ExperiencePointsAdded(aExperiencePointsAdded), SyncedXP(aSyncedXP) {}
