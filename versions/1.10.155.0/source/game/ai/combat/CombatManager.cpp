#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatmanager.h"

SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);

void CombatManager::AddCombatant(Actor *apActor) {}
