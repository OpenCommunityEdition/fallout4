#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/xpchangedata.h"

class BSTArrayHeapAllocator;
class TESQuest;
struct HUDNotificationEvent;
struct XPChangeData;
namespace nsHUDTypes { class ObjectiveData; }

enum class EnemyHealthTargetType {
    VATS,
    AUTO_AIM,
    ACTIVATE,
    NO_TARGET,
};

enum class CrosshairMode {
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

inline bool IsWeaponReticle(CrosshairMode aeMode) {
    return aeMode >= CrosshairMode::HOLSTERED && aeMode <= CrosshairMode::ADS;
}

enum class ExplosiveAmmoType {
    GRENADE = 1,
    MINE,
};

enum class ExplosiveIndicatorType {
    GRENADE,
    DESTRUCTIBLEOBJECT,
    MINE,
};

namespace nsHUDTypes {

class ObjectiveData {
public:
    ObjectiveData(const HUDNotificationEvent &arEvent);
    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};

class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent &arEvent);
    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;
    BSFixedString MessageType;
    TESQuest *pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

}  // namespace nsHUDTypes
