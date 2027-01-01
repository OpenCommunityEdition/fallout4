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
    HUDExperienceUpdateEvent(const XPChangeData &arValue) : BSTValueEvent(arValue) {}
    HUDExperienceUpdateEvent(BSTValueEventFlag) {}
};

struct ExperienceMeterDisplayData {
    ExperienceMeterDisplayData(unsigned int aXPAmount, float aProgressPecent, bool aShowLevelUp, bool aSyncedXP);
    bool operator==(const ExperienceMeterDisplayData & arRHS) const;
    unsigned int XPAmount;
    float ProgressPercent;
    bool ShowLevelUp;
    bool SyncedXP;
};

struct ExperienceModelData {
    ExperienceModelData(const XPChangeData & arData);
    bool operator==(const ExperienceModelData & arRHS) const;
    float ConvertProgressToExperience(float aProgress) const;
    XPChangeData ChangeData;
    float FinalExperiencePoints;
    float CurrentLevelThreshhold;
    float NextLevelThresshold;
    float PointsInThisLevel;
    float InitialLevelProgress;
    float FinalLevelProgress;
};

class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {
public:
    ExperienceMeterDisplayEvent(const ExperienceMeterDisplayData &arValue) : BSTValueEvent(arValue) {}
    ExperienceMeterDisplayEvent(BSTValueEventFlag) {}
};

struct HUDNotificationEvent {
    HUDNotificationEvent(const MapMarkerData & arMessageType, const XPChangeData & arQuest);
    HUDNotificationEvent(const BSFixedString & arMessageType, BGSQuestObjective & arQuest);
    HUDNotificationEvent(TESQuest & arMessageType, const XPChangeData & arQuest);
    HUDNotificationEvent(const BSFixedString & arMessageType, TESQuest & arQuest);
    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest * pQuest;
    BGSQuestObjective * pObjective;
    const MapMarkerData * pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};
