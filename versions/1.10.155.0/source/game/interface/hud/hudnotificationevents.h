#pragma once
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/xpchangedata.h"

class BGSQuestObjective;
class MapMarkerData;
class TESQuest;
struct ExperienceMeterDisplayData;
struct ExperienceModelData;
struct XPChangeData;

class HUDExperienceUpdateEvent : public BSTValueEvent<XPChangeData> {
public:
    HUDExperienceUpdateEvent(const XPChangeData & arValue);
    HUDExperienceUpdateEvent(BSTValueEventFlag arValue);
};

struct ExperienceMeterDisplayData {
    ExperienceMeterDisplayData(unsigned int aXPAmount, float aProgressPecent, bool aShowLevelUp, bool aSyncedXP);
    bool operator==(const ExperienceMeterDisplayData & arRHS) const;
    unsigned int XPAmount;  // 0x0
    float ProgressPercent;  // 0x4
    bool ShowLevelUp;  // 0x8
    bool SyncedXP;  // 0x9
};

struct ExperienceModelData {
    ExperienceModelData(const XPChangeData & arData);
    bool operator==(const ExperienceModelData & arRHS) const;
    float ConvertProgressToExperience(float aProgress) const;
    XPChangeData ChangeData;  // 0x0
    float FinalExperiencePoints;  // 0x10
    float CurrentLevelThreshhold;  // 0x14
    float NextLevelThresshold;  // 0x18
    float PointsInThisLevel;  // 0x1c
    float InitialLevelProgress;  // 0x20
    float FinalLevelProgress;  // 0x24
};

class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {
public:
    ExperienceMeterDisplayEvent(const ExperienceMeterDisplayData & arValue);
    ExperienceMeterDisplayEvent(BSTValueEventFlag arValue);
};

struct HUDNotificationEvent {
    HUDNotificationEvent(const MapMarkerData & arMessageType, const XPChangeData & arQuest);
    HUDNotificationEvent(const BSFixedString & arMessageType, BGSQuestObjective & arQuest);
    HUDNotificationEvent(TESQuest & arMessageType, const XPChangeData & arQuest);
    HUDNotificationEvent(const BSFixedString & arMessageType, TESQuest & arQuest);
    BSFixedString MessageType;  // 0x0
    BSFixedStringCS MessageTitle;  // 0x8
    TESQuest * pQuest;  // 0x10
    BGSQuestObjective * pObjective;  // 0x18
    const MapMarkerData * pMarkerData;  // 0x20
    BSTOptional<XPChangeData> XPChange;  // 0x28
    bool SuppressNotification;  // 0x3c
};
