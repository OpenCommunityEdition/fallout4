// The inline functions and templates of headers that the original's compiler wrote out for DebugTextNpcAi.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesactorbase.h"
#endif

#ifdef BETAVERSION
template unsigned int AddUnique<TESActorBase *, BSScrapArrayAllocator>(BSTArray<TESActorBase *, BSScrapArrayAllocator> &, TESActorBase *const &);
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::ConstructItems<TESActorBase *const &>(unsigned int, unsigned int, TESActorBase *const &);
template unsigned int Find<TESActorBase *, ArrayEqualFunctor<TESActorBase *, TESActorBase *>, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &, unsigned int, ArrayEqualFunctor<TESActorBase *, TESActorBase *> const &);
template unsigned int Find<TESActorBase *, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &);
template BSScrapArray<TESActorBase *>::BSScrapArray<TESActorBase *>();
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::BSTArray<TESActorBase *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESActorBase *>::BSTArrayConstIterator(TESActorBase *const *);
template BSTArrayIterator<TESActorBase *>::BSTArrayIterator(TESActorBase **);
template NiPointer<ActorKnowledge>::NiPointer(ActorKnowledge *);
template NiPointer<DetectionState>::NiPointer(NiPointer<DetectionState> const &);
template NiPointer<DetectionState>::NiPointer(DetectionState *);
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::~BSTArray<TESActorBase *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESActorBase *>::~BSTArrayConstIterator<TESActorBase *>();
template BSTArrayIterator<TESActorBase *>::~BSTArrayIterator<TESActorBase *>();
template NiPointer<ActorKnowledge>::~NiPointer<ActorKnowledge>();
template NiPointer<DetectionState>::~NiPointer<DetectionState>();
template bool BSTArrayConstIterator<TESActorBase *>::operator!=(BSTArrayConstIterator<TESActorBase *> const &) const;
template TESActorBase *const & BSTArray<TESActorBase *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template DetectionState * NiPointer<DetectionState>::operator->() const;
template TESActorBase *& BSTArrayIterator<TESActorBase *>::operator*() const;
template BSTArrayIterator<TESActorBase *> & BSTArrayIterator<TESActorBase *>::operator++();
template bool ArrayEqualFunctor<TESActorBase *, TESActorBase *>::operator()(TESActorBase *const &, TESActorBase *const &) const;
template ActorKnowledge * NiPointer<ActorKnowledge>::Acquire(ActorKnowledge *);
template DetectionState * NiPointer<DetectionState>::Acquire(DetectionState *);
template unsigned int BSTArray<TESActorBase *, BSScrapArrayAllocator>::Add(TESActorBase *const &);
template unsigned int BSTArray<TESActorBase *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<ActorKnowledge>::Release(ActorKnowledge *);
template void NiPointer<DetectionState>::Release(DetectionState *);
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::end() const;
#endif
