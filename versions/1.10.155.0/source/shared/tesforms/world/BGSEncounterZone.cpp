#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"

SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);

BGSEncounterZone::~BGSEncounterZone() {}

void BGSEncounterZone::SetDetachTime(unsigned int aiVal) {
    GameData.iDetachTime = aiVal;
    AddChange(-2147483648);
}

void BGSEncounterZone::SetZoneLevel(unsigned short aiVal) {
    GameData.sZoneLevel = aiVal;
    AddChange(-2147483648);
}

void BGSEncounterZone::DetermineLevel() {
    if (GameData.sZoneLevel == 0) {
        GameData.sZoneLevel = GetCalcedZoneLevel();
        AddChange(-2147483648);
    }
}

bool BGSEncounterZone::GetLocationCleared() const {
    if (Data.pLocation)
        return Data.pLocation->QLocationCleared();
    return false;
}
