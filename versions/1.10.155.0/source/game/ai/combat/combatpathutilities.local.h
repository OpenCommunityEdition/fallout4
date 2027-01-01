#pragma once
#include "game/ai/combat/combatobject.h"

class CombatCoveredPath;
class CombatPath;
template <class T, class U, class V> class CombatPathT;
template <class T> class CombatSharedPathT;

namespace `anonymous-namespace' {

template <class T, class U>
class AutoRegisterCombatPath : public AutoRegisterCombatObject<CombatPathT<CombatPath, T, U> >, public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, T, U> >, public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, T, U> >, public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, T, U> > {
};

}  // namespace `anonymous-namespace'
