// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFlowControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorParallel;
class __declspec(dllexport) CombatBehaviorRepeat;
class __declspec(dllexport) CombatBehaviorTreeNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Add<unsigned int, float>(unsigned int, float);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::ConstructItems<unsigned int, float>(unsigned int, unsigned int, unsigned int, float);
template BSScrapArray<BSTTuple<unsigned int, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<CombatBehaviorThread *>::BSTArrayConstIterator(CombatBehaviorThread *const *);
template BSTArrayConstIterator<CombatBehaviorThread *>::BSTArrayConstIterator(BSTArrayConstIterator<CombatBehaviorThread *> const &);
template BSTArrayIterator<CombatBehaviorThread *>::BSTArrayIterator(CombatBehaviorThread **);
template BSTArrayIterator<CombatBehaviorThread *>::BSTArrayIterator(BSTArrayIterator<CombatBehaviorThread *> const &);
template BSTArrayConstIterator<CombatBehaviorThread *>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatBehaviorThread *>::~BSTArrayIterator();
template BSTArrayIterator<CombatBehaviorThread *> const & BSTArrayIterator<CombatBehaviorThread *>::operator=(BSTArrayIterator<CombatBehaviorThread *> const &);
template bool BSTArrayConstIterator<CombatBehaviorThread *>::operator!=(BSTArrayConstIterator<CombatBehaviorThread *> const &) const;
template CombatBehaviorThread *& BSTArrayIterator<CombatBehaviorThread *>::operator*() const;
template BSTArrayIterator<CombatBehaviorThread *> & BSTArrayIterator<CombatBehaviorThread *>::operator++();
template unsigned int BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<CombatBehaviorThread *>);
template bool BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template BSTArrayIterator<CombatBehaviorThread *> BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<CombatBehaviorThread *>);
template BSTArrayIterator<CombatBehaviorThread *> BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatBehaviorThread *> BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator>::end();
