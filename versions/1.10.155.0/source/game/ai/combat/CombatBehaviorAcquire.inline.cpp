// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorAcquire.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &, CombatBehaviorAcquireResource::FLAGS const &);
template NiPointer<CombatPath>::NiPointer(NiPointer<CombatPath> const &);
template unsigned int BSTArray<float, BSScrapArrayAllocator>::Add(float const &);
template FindObjectIterator::ObjectData const & BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template InteractionUtils::EntryPoint & BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::GetFirst();
template InteractionUtils::MarkerData & BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::GetFirst();
