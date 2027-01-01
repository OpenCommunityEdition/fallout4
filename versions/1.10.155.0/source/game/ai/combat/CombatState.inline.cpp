// The inline functions and templates of headers that the original's compiler wrote out for CombatState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<CombatThreat> const &>(unsigned int, unsigned int, NiPointer<CombatThreat> const &);
template bool BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::CopyTo<NiPointer<CombatThreat>, BSTArrayHeapAllocator>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<NiPointer<CombatThreat>, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>> const &);
template bool IsInArray<NiPointer<CombatThreat>, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &, ArrayEqualFunctor<NiPointer<CombatThreat>, NiPointer<CombatThreat>> const &);
template bool IsInArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator, NiPointer<CombatThreat>>(BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> const &, NiPointer<CombatThreat> const &);
template BSScrapArray<NiPointer<CombatThreat>>::BSScrapArray<NiPointer<CombatThreat>>();
template BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>();
template BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>();
template BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>();
template BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::BSTArray<UnreachableLocation, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<CombatThreat>>::BSTArrayConstIterator(NiPointer<CombatThreat> const *);
template BSTArrayIterator<NiPointer<CombatThreat>>::BSTArrayIterator(NiPointer<CombatThreat> *);
template NiPointer<CombatThreat>::NiPointer(NiPointer<CombatThreat> const &);
template NiPointer<CombatThreat>::NiPointer(CombatThreat *);
template NiPointer<CombatThreat>::NiPointer<CombatThreat>();
template BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::~BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>();
template BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>();
template BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::~BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>();
template BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::~BSTArray<UnreachableLocation, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<CombatThreat>>::~BSTArrayConstIterator<NiPointer<CombatThreat>>();
template BSTArrayIterator<NiPointer<CombatThreat>>::~BSTArrayIterator<NiPointer<CombatThreat>>();
template NiPointer<CombatThreat>::~NiPointer<CombatThreat>();
template NiPointer<CombatThreat> & NiPointer<CombatThreat>::operator=(NiPointer<CombatThreat> const &);
template NiPointer<CombatThreat> & NiPointer<CombatThreat>::operator=(CombatThreat *);
template bool NiPointer<CombatThreat>::operator==(NiPointer<CombatThreat> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatThreat>>::operator!=(BSTArrayConstIterator<NiPointer<CombatThreat>> const &) const;
template NiPointer<CombatThreat> & BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatThreat> const & BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatUnreachableTarget & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatUnreachableTarget const & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template UnreachableLocation & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template UnreachableLocation const & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<CombatThreat> const & BSTArrayConstIterator<NiPointer<CombatThreat>>::operator*() const;
template NiPointer<CombatThreat> & BSTArrayIterator<NiPointer<CombatThreat>>::operator*() const;
template BSTArrayConstIterator<NiPointer<CombatThreat>> & BSTArrayConstIterator<NiPointer<CombatThreat>>::operator++();
