// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptTimerEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <new>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstbinaryheap.inl"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.local.h"

template bool BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator==<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::ConditionalRemove<GameScript::RemoveTimerItemWithObjectFunctor>(GameScript::RemoveTimerItemWithObjectFunctor const &);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::ConstructItems<GameScript::TimerEventHandler::WaitingTimer const &>(unsigned int, unsigned int, GameScript::TimerEventHandler::WaitingTimer const &);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::Find<GameScript::FindTimerItemWithObjectAndIDFunctor>(GameScript::FindTimerItemWithObjectAndIDFunctor const &, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> &) const;
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::FindImpl<GameScript::FindTimerItemWithObjectAndIDFunctor>(GameScript::FindTimerItemWithObjectAndIDFunctor const &, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> &) const;
template unsigned int BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::FindInHeap<GameScript::FindTimerItemWithObjectAndIDFunctor>(GameScript::FindTimerItemWithObjectAndIDFunctor const &) const;
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<GameScript::ScriptTimerRelayFunctor>(GameScript::ScriptTimerRelayFunctor &) const;
template void BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::ForEach<GameScript::ScriptTimerRelayFunctor>(GameScript::ScriptTimerRelayFunctor &) const;
template void BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::ForEachImpl<GameScript::ScriptTimerRelayFunctor>(GameScript::ScriptTimerRelayFunctor &) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[18]>(char const (&)[18], BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<int>(int &) const;
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::RemoveAt<GameScript::FindTimerItemWithObjectAndIDFunctor>(GameScript::FindTimerItemWithObjectAndIDFunctor const &);
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::RemoveAtImpl<GameScript::FindTimerItemWithObjectAndIDFunctor>(GameScript::FindTimerItemWithObjectAndIDFunctor const &);
template BSStorageDefs::ErrorCode BSStorage::Write<int>(int);
template void BSStorageDefs::StreamBuffer::Write<int>(int);
template BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::BSTArrayConstIterator(GameScript::TimerEventHandler::WaitingTimer const *);
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>>::BSTDefaultBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare>::BSTDefaultBinaryHeap(unsigned int);
template BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::BSTPriorityQueue(unsigned int);
template BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::BSTPriorityQueue(unsigned int);
template BSTSingletonSDM<GameScript::TimerEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::Internal::ScriptTimer *);
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::~BSTBinaryHeap();
template BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::~BSTBinaryHeap();
template BSTDefaultBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>>::~BSTDefaultBinaryHeap();
template BSTDefaultBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare>::~BSTDefaultBinaryHeap();
template BSTSingletonSDM<GameScript::TimerEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator=(GameScript::Internal::ScriptTimer *);
template bool BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator==(GameScript::Internal::ScriptTimer const *) const;
template bool BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator!=(BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator!=(GameScript::Internal::ScriptTimer const *) const;
template GameScript::TimerEventHandler::WaitingTimer & BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template GameScript::Internal::ScriptTimer * BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template GameScript::TimerEventHandler::WaitingTimer const & BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator*() const;
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> & BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, unsigned int, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(unsigned int, float) const;
template GameScript::Internal::ScriptTimer * BSTSmartPointerIntrusiveRefCount<GameScript::Internal::ScriptTimer>::Acquire(GameScript::Internal::ScriptTimer *);
template unsigned int BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Add(GameScript::TimerEventHandler::WaitingTimer const &);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::AdjustPriority(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::AdjustPriorityHelper(unsigned int);
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::AdjustPriorityImpl(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::Clear(bool);
template void BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::Clear(bool);
template void BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::ClearImpl(bool);
template void BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::ClearImpl(bool);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template GameScript::TimerEventHandler::WaitingTimer const & BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::Peek(GameScript::TimerEventHandler::WaitingTimer &) const;
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::Peek(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> &) const;
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PeekImpl(GameScript::TimerEventHandler::WaitingTimer &) const;
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PeekImpl(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> &) const;
template bool BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::Pop();
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::Pop();
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PopImpl();
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PopImpl();
template bool BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::Push(GameScript::TimerEventHandler::WaitingTimer const &);
template bool BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::Push(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PushImpl(GameScript::TimerEventHandler::WaitingTimer const &);
template bool BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PushImpl(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, ::BSTDefaultBinaryHeap>::QSize() const;
template unsigned int BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, ::BSTDefaultBinaryHeap>::QSize() const;
template unsigned int BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::QSizeImpl() const;
template unsigned int BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::QSizeImpl() const;
template void BSTSmartPointerIntrusiveRefCount<GameScript::Internal::ScriptTimer>::Release(GameScript::Internal::ScriptTimer *);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveLast();
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveLast();
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<GameScript::TimerEventHandler::WaitingTimer, 16>::Swap(GameScript::TimerEventHandler::WaitingTimer *, GameScript::TimerEventHandler::WaitingTimer *);
template void BSTArrayInternal::SwapItems<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, 8>::Swap(BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> *, BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, unsigned int a1, BSScript::IVirtualMachine * a2) { ::new (p) GameScript::TimerEventHandler::WaitingTimer(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) GameScript::TimerEventHandler::WaitingTimer(); }
#pragma inline_depth()
