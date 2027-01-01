// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMovementRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) CombatBehaviorAccessors;

#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatpath.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireResource>();
template CombatBehaviorAcquireResource * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireResource>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireResource>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireResource>();
template NiPointer<CombatPath>::NiPointer(CombatPath *);
