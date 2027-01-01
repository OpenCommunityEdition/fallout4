// The inline functions and templates of headers that the original's compiler wrote out for ActorKnowledge.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorKnowledge;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"

template unsigned int BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::Add<ActorKnowledge *>(ActorKnowledge *);
template unsigned int BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::Add<DetectionListener *>(DetectionListener *);
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::ConstructItems<ActorKnowledge *>(unsigned int, unsigned int, ActorKnowledge *);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::ConstructItems<DetectionListener *>(unsigned int, unsigned int, DetectionListener *);
template unsigned int Find<NiPointer<ActorKnowledge>, ArrayEqualFunctor<NiPointer<ActorKnowledge>, ActorKnowledge *>, BSTArrayHeapAllocator, ActorKnowledge *>(BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> const &, ActorKnowledge *const &, unsigned int, ArrayEqualFunctor<NiPointer<ActorKnowledge>, ActorKnowledge *> const &);
template unsigned int Find<NiPointer<DetectionListener>, ArrayEqualFunctor<NiPointer<DetectionListener>, DetectionListener *>, BSTArrayHeapAllocator, DetectionListener *>(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> const &, DetectionListener *const &, unsigned int, ArrayEqualFunctor<NiPointer<DetectionListener>, DetectionListener *> const &);
template unsigned int Find<NiPointer<DetectionListener>, BSTArrayHeapAllocator, DetectionListener *>(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> const &, DetectionListener *const &);
template bool IsInArray<NiPointer<ActorKnowledge>, ArrayEqualFunctor<NiPointer<ActorKnowledge>, ActorKnowledge *>, BSTArrayHeapAllocator, ActorKnowledge *>(BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> const &, ActorKnowledge *const &, ArrayEqualFunctor<NiPointer<ActorKnowledge>, ActorKnowledge *> const &);
template bool IsInArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator, ActorKnowledge *>(BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> const &, ActorKnowledge *const &);
template bool IsInArray<NiPointer<DetectionListener>, ArrayEqualFunctor<NiPointer<DetectionListener>, DetectionListener *>, BSTArrayHeapAllocator, DetectionListener *>(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> const &, DetectionListener *const &, ArrayEqualFunctor<NiPointer<DetectionListener>, DetectionListener *> const &);
template bool IsInArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator, DetectionListener *>(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> const &, DetectionListener *const &);
template BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<DetectionListener>>::BSTArrayConstIterator(NiPointer<DetectionListener> const *);
template BSTArrayConstIterator<NiPointer<DetectionListener>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<DetectionListener>> const &);
template BSTArrayIterator<NiPointer<DetectionListener>>::BSTArrayIterator(NiPointer<DetectionListener> *);
template BSTArrayIterator<NiPointer<DetectionListener>>::BSTArrayIterator(BSTArrayIterator<NiPointer<DetectionListener>> const &);
template NiPointer<DetectionListener>::NiPointer(DetectionListener *);
template NiPointer<DetectionState>::NiPointer();
template BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<DetectionListener>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<DetectionListener>>::~BSTArrayIterator();
template NiPointer<DetectionListener>::~NiPointer();
template BSTArrayIterator<NiPointer<DetectionListener>> const & BSTArrayIterator<NiPointer<DetectionListener>>::operator=(BSTArrayIterator<NiPointer<DetectionListener>> const &);
template NiPointer<DetectionState> & NiPointer<DetectionState>::operator=(DetectionState *);
template bool NiPointer<ActorKnowledge>::operator==(ActorKnowledge *) const;
template bool NiPointer<DetectionListener>::operator==(DetectionListener *) const;
template bool BSTArrayConstIterator<NiPointer<DetectionListener>>::operator!=(BSTArrayConstIterator<NiPointer<DetectionListener>> const &) const;
template NiPointer<ActorKnowledge> & BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<ActorKnowledge> const & BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<DetectionListener> const & BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template DetectionListener * NiPointer<DetectionListener>::operator->() const;
template NiPointer<DetectionListener> & BSTArrayIterator<NiPointer<DetectionListener>>::operator*() const;
template BSTArrayIterator<NiPointer<DetectionListener>> & BSTArrayIterator<NiPointer<DetectionListener>>::operator++();
template bool ArrayEqualFunctor<NiPointer<ActorKnowledge>, ActorKnowledge *>::operator()(NiPointer<ActorKnowledge> const &, ActorKnowledge *const &) const;
template bool ArrayEqualFunctor<NiPointer<DetectionListener>, DetectionListener *>::operator()(NiPointer<DetectionListener> const &, DetectionListener *const &) const;
template DetectionListener * NiPointer<DetectionListener>::Acquire(DetectionListener *);
template unsigned int BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<DetectionListener>>);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<DetectionListener>::Release(DetectionListener *);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<DetectionListener>> BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<DetectionListener>>);
template BSTArrayIterator<NiPointer<DetectionListener>> BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<DetectionListener>>);
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<DetectionListener>> BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<DetectionListener>> BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::end();
