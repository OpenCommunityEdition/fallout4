// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorAvoidThreat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) CombatThreat;
class __declspec(dllexport) AITimer;

#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorResetResource, BSFixedString>(BSFixedString const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorResetResource>();
template CombatBehaviorResetResource * CombatBehaviorStack::GetObjectA<CombatBehaviorResetResource>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorResetResource>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorResetResource>();
template bool NiPointer<CombatThreat>::operator!=(CombatThreat *) const;
template BSTArrayConstIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<CombatThreat>> BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::end() const;
