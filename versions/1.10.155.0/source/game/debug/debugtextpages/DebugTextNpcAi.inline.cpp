// The inline functions and templates of headers that the original's compiler wrote out for DebugTextNpcAi.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/tescamerastate.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesactorbase.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template unsigned int AddUnique<TESActorBase *, BSScrapArrayAllocator>(BSTArray<TESActorBase *, BSScrapArrayAllocator> &, TESActorBase *const &);
template CustomActorPackageData * BSBetaDyncast<CustomActorPackageData *, ActorPackageData *>(ActorPackageData *);
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::ConstructItems<TESActorBase *const &>(unsigned int, unsigned int, TESActorBase *const &);
template unsigned int Find<TESActorBase *, ArrayEqualFunctor<TESActorBase *, TESActorBase *>, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &, unsigned int, ArrayEqualFunctor<TESActorBase *, TESActorBase *> const &);
template unsigned int Find<TESActorBase *, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &);
template BSScrapArray<TESActorBase *>::BSScrapArray();
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<TESActorBase *>::BSTArrayConstIterator(TESActorBase *const *);
template BSTArrayIterator<TESActorBase *>::BSTArrayIterator(TESActorBase **);
template NiPointer<ActorKnowledge>::NiPointer(ActorKnowledge *);
template NiPointer<DetectionState>::NiPointer(NiPointer<DetectionState> const &);
template NiPointer<DetectionState>::NiPointer(DetectionState *);
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESActorBase *>::~BSTArrayConstIterator();
template BSTArrayIterator<TESActorBase *>::~BSTArrayIterator();
template NiPointer<ActorKnowledge>::~NiPointer();
template NiPointer<DetectionState>::~NiPointer();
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
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::GetAt(unsigned int) const;
template struct Emit<const NiPointer<DetectionState> & (ActorKnowledge::*)() const, &ActorKnowledge::QDetectionState>;
template void NiPointer<ActorKnowledge>::Release(ActorKnowledge *);
template void NiPointer<DetectionState>::Release(DetectionState *);
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::end() const;
#endif
