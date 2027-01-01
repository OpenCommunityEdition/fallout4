#pragma once

struct XPChangeData;

struct XPChangeData {
    XPChangeData(unsigned int aPlayerLevel, float aIntialExperiencePoints, float aExperiencePointsAdded, bool aSyncedXP);
    bool operator==(const XPChangeData & arRHS) const;
    unsigned int PlayerLevel;  // 0x0
    float InitialExperiencePoints;  // 0x4
    float ExperiencePointsAdded;  // 0x8
    bool SyncedXP;  // 0xc
};
