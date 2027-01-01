// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinggoal.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorFallbackSelector<WeightedRandomChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelectorFixed>(BGSLoadGameBuffer *, NiPointer<CombatTargetSelectorFixed> &);
template void Shuffle<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator> &);
template BSScrapArray<BSPathingGoal>::BSScrapArray();
template BSTArray<BSPathingGoal, BSScrapArrayAllocator>::BSTArray();
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::CombatBehaviorTreeNodeObject1(CombatBehaviorRepeat::FLAGS const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template NiPointer<CombatTargetSelectorFixed>::NiPointer();
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template NiPointer<CombatTargetSelectorFixed>::~NiPointer();
template NiPointer<CombatTargetSelectorFixed> & NiPointer<CombatTargetSelectorFixed>::operator=(CombatTargetSelectorFixed *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Abort(CombatBehaviorThread *) const;
template CombatTargetSelectorFixed * NiPointer<CombatTargetSelectorFixed>::Acquire(CombatTargetSelectorFixed *);
template unsigned int BSTArray<BSPathingGoal, BSScrapArrayAllocator>::AddUninitialized();
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Exit(CombatBehaviorThread *) const;
template NiPoint3 const & BSTArray<NiPoint3, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetType() const;
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void NiPointer<CombatTargetSelectorFixed>::Release(CombatTargetSelectorFixed *);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
