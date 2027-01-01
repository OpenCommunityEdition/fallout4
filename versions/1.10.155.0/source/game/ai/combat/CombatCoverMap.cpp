#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatcovermap.h"

SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);

bool CombatCoverSegment::CheckFree(float afWidth) const {
    return !pCoverLocation && fEnd - fStart >= afWidth;
}
