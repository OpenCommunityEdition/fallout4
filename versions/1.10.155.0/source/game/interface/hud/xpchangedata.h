#pragma once

struct XPChangeData;

struct XPChangeData {
    XPChangeData(unsigned int aPlayerLevel, float aIntialExperiencePoints, float aExperiencePointsAdded, bool aSyncedXP);
    bool operator==(const XPChangeData & arRHS) const;
    unsigned int PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};
