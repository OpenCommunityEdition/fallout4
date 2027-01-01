#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combattargetselector.local.h"

SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);

namespace {

AutoRegisterCombatObject<CombatTargetSelectorStandard> registerCombatTargetSelectorStandard;
AutoRegisterCombatObject<CombatTargetSelectorPreferred> registerCombatTargetSelectorPreferred;
AutoRegisterCombatObject<CombatTargetSelectorFixed> registerCombatTargetSelectorFixed;
AutoRegisterCombatObject<CombatTargetSelectorRandom> registerCombatTargetSelectorRandom;

}  // namespace
