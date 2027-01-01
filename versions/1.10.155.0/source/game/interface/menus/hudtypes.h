#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/countdowntimer.h"

class BSTArrayHeapAllocator;
class TESQuest;
struct HUDNotificationEvent;
struct XPChangeData;
namespace nsHUDTypes { class ObjectiveData; }

enum EnemyHealthTargetType {
    VATS,
    AUTO_AIM,
    ACTIVATE,
    NO_TARGET,
};

enum CrosshairMode {
    INVALID,
    HOLSTERED,
    MELEE,
    HAND_TO_HAND,
    GUN,
    ADS_NO_SCOPE,
    ADS,
    COMMAND,
    ACTIVATE,
};

enum ExplosiveAmmoType {
    GRENADE = 1,
    MINE,
};

enum ExplosiveIndicatorType {
    GRENADE,
    DESTRUCTIBLEOBJECT,
    MINE,
};

namespace nsHUDTypes {

class ObjectiveData {
public:
    ObjectiveData(const HUDNotificationEvent & arEvent);
    BSFixedStringCS strObjectiveName;  // 0x0
    bool bCompleted;  // 0x8
    bool OrWithPrevious;  // 0x9
};

class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent & arEvent);
    BSFixedStringCS Title;  // 0x0
    BSFixedStringCS Prefix;  // 0x8
    BSFixedString strSoundName;  // 0x10
    BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;  // 0x18
    BSFixedString MessageType;  // 0x30
    TESQuest * pQuest;  // 0x38
    CountdownTimer WaitTime;  // 0x40
    BSTOptional<XPChangeData> XPChange;  // 0x58
};

}  // namespace nsHUDTypes
