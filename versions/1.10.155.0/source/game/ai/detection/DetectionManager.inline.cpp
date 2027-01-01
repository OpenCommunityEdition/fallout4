// The inline functions and templates of headers that the original's compiler wrote out for DetectionManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorKnowledge;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstpriorityqueue.h"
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
#include "game/ai/detection/detectionmanager.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<ActorKnowledge> const &>(unsigned int, unsigned int, NiPointer<ActorKnowledge> const &);
template void BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<DetectionState> const &>(unsigned int, unsigned int, NiPointer<DetectionState> const &);
template unsigned int Find<NiPointer<ActorKnowledge>, ArrayEqualFunctor<NiPointer<ActorKnowledge>, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator, NiPointer<ActorKnowledge>>(BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> const &, NiPointer<ActorKnowledge> const &, unsigned int, ArrayEqualFunctor<NiPointer<ActorKnowledge>, NiPointer<ActorKnowledge>> const &);
template unsigned int Find<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator, NiPointer<ActorKnowledge>>(BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> const &, NiPointer<ActorKnowledge> const &);
template BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<DetectionState>>::BSTArrayConstIterator(NiPointer<DetectionState> const *);
template BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare>::BSTDefaultBinaryHeap(unsigned int);
template BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::BSTPriorityQueue(unsigned int);
template BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<DetectionState>>::~BSTArrayConstIterator();
template BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::~BSTBinaryHeap();
template BSTDefaultBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare>::~BSTDefaultBinaryHeap();
template NiPointer<ActorKnowledge> & NiPointer<ActorKnowledge>::operator=(NiPointer<ActorKnowledge> const &);
template NiPointer<DetectionState> & NiPointer<DetectionState>::operator=(NiPointer<DetectionState> const &);
template bool NiPointer<ActorKnowledge>::operator==(NiPointer<ActorKnowledge> const &) const;
template bool BSTArrayConstIterator<NiPointer<DetectionState>>::operator!=(BSTArrayConstIterator<NiPointer<DetectionState>> const &) const;
template NiPointer<DetectionState> const & BSTArrayConstIterator<NiPointer<DetectionState>>::operator*() const;
template BSTArrayConstIterator<NiPointer<DetectionState>> & BSTArrayConstIterator<NiPointer<DetectionState>>::operator++();
template bool ArrayEqualFunctor<NiPointer<ActorKnowledge>, NiPointer<ActorKnowledge>>::operator()(NiPointer<ActorKnowledge> const &, NiPointer<ActorKnowledge> const &) const;
template unsigned int BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::Add(NiPointer<ActorKnowledge> const &);
template unsigned int BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::Add(NiPointer<DetectionState> const &);
template unsigned int BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::AdjustPriority(NiPointer<ActorKnowledge> const &);
template bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::AdjustPriorityHelper(unsigned int);
template bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::AdjustPriorityImpl(NiPointer<ActorKnowledge> const &);
template void BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::Clear(bool);
template void BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::ClearImpl(bool);
template void BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<ActorKnowledge> const & BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<DetectionState> & BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::Peek(NiPointer<ActorKnowledge> &) const;
template bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::PeekImpl(NiPointer<ActorKnowledge> &) const;
template bool BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::Pop();
template bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::PopImpl();
template bool BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::Push(NiPointer<ActorKnowledge> const &);
template bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::PushImpl(NiPointer<ActorKnowledge> const &);
template unsigned int BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, ::BSTDefaultBinaryHeap>::QEmpty() const;
template unsigned int BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::QSizeImpl() const;
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::RemoveLast();
template void BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::RemoveLast();
template bool BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<NiPointer<ActorKnowledge>, 8>::Swap(NiPointer<ActorKnowledge> *, NiPointer<ActorKnowledge> *);
template BSTArrayConstIterator<NiPointer<DetectionState>> BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<DetectionState>> BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>::AppendTo<NiPointer<DetectionState>, BSTArrayHeapAllocator>(BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> &) const;
#endif
