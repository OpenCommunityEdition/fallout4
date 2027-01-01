// The inline functions and templates of headers that the original's compiler wrote out for IOManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IOTask;
class __declspec(dllexport) BSTaskThread;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/bstlocklessqueue.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanager.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSSwap<IOTask *>(IOTask *&, IOTask *&);
template void BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &);
template void BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTaskManagerWaitAction> *const &>(unsigned int, unsigned int, BSTEventSink<BSTaskManagerWaitAction> *const &);
template unsigned int Find<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>(BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> const &);
template unsigned int Find<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>(BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &);
template unsigned int Find<BSTEventSink<BSTaskManagerWaitAction> *, ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction> *, BSTEventSink<BSTaskManagerWaitAction> *>, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerWaitAction> *>(BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerWaitAction> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction> *, BSTEventSink<BSTaskManagerWaitAction> *> const &);
template unsigned int Find<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerWaitAction> *>(BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerWaitAction> *const &);
template bool IsInArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>(BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> const &);
template bool IsInArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>(BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &);
template bool IsInArray<BSTEventSink<BSTaskManagerWaitAction> *, ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction> *, BSTEventSink<BSTaskManagerWaitAction> *>, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerWaitAction> *>(BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerWaitAction> *const &, ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction> *, BSTEventSink<BSTaskManagerWaitAction> *> const &);
template bool IsInArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator, BSTEventSink<BSTaskManagerWaitAction> *>(BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTaskManagerWaitAction> *const &);
template IOTask *&& std::move<IOTask *&>(IOTask *&);
template BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>();
template BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>::BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::BSTArrayConstIterator(BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTaskManagerWaitAction> *>::BSTArrayConstIterator(BSTEventSink<BSTaskManagerWaitAction> *const *);
template BSTArrayConstIterator<IOManager::DBEntry>::BSTArrayConstIterator(IOManager::DBEntry const *);
template BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::BSTArrayIterator(BSTEventSink<BSTaskManagerTaskCycleComleteEvent> **);
template BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *>::BSTArrayIterator(BSTEventSink<BSTaskManagerWaitAction> **);
template BSTArrayIterator<IOManager::DBEntry>::BSTArrayIterator(IOManager::DBEntry *);
template BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::BSTEventSource<BSTaskManagerTaskCycleComleteEvent>();
template BSTEventSource<BSTaskManagerWaitAction>::BSTEventSource<BSTaskManagerWaitAction>();
template NiPointer<IOTask>::NiPointer(NiPointer<IOTask> const &);
template NiPointer<IOTask>::NiPointer(IOTask *);
template BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1>::PtrMultiProdCons<IOTask, 512, 1>();
template BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::~BSTArrayConstIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>();
template BSTArrayConstIterator<BSTEventSink<BSTaskManagerWaitAction> *>::~BSTArrayConstIterator<BSTEventSink<BSTaskManagerWaitAction> *>();
template BSTArrayConstIterator<IOManager::DBEntry>::~BSTArrayConstIterator<IOManager::DBEntry>();
template BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::~BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>();
template BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *>::~BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *>();
template BSTArrayIterator<IOManager::DBEntry>::~BSTArrayIterator<IOManager::DBEntry>();
template BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::~BSTEventSource<BSTaskManagerTaskCycleComleteEvent>();
template BSTEventSource<BSTaskManagerWaitAction>::~BSTEventSource<BSTaskManagerWaitAction>();
template NiPointer<IOTask> & NiPointer<IOTask>::operator=(IOTask *);
template bool NiPointer<IOTask>::operator==(NiPointer<IOTask> const &) const;
template bool NiPointer<IOTask>::operator==(IOTask *) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTaskManagerWaitAction> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTaskManagerWaitAction> *> const &) const;
template bool BSTArrayConstIterator<IOManager::DBEntry>::operator!=(BSTArrayConstIterator<IOManager::DBEntry> const &) const;
template BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const & BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTaskManagerWaitAction> *const & BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template IOManager::DBEntry * BSTArrayIterator<IOManager::DBEntry>::operator->() const;
template BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *& BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::operator*() const;
template BSTEventSink<BSTaskManagerWaitAction> *& BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *>::operator*() const;
template IOManager::DBEntry & BSTArrayIterator<IOManager::DBEntry>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> & BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *> & BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *>::operator++();
template BSTArrayIterator<IOManager::DBEntry> & BSTArrayIterator<IOManager::DBEntry>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *>::operator()(BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &, BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction> *, BSTEventSink<BSTaskManagerWaitAction> *>::operator()(BSTEventSink<BSTaskManagerWaitAction> *const &, BSTEventSink<BSTaskManagerWaitAction> *const &) const;
template IOTask * NiPointer<IOTask>::Acquire(IOTask *);
template unsigned int BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTaskManagerWaitAction> *const &);
template unsigned int BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1>::Clear();
template void BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template IOTask * BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::GetSuccessor(IOTask *);
template void BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template IOTask * BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1>::Next();
template void BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::Notify(BSTaskManagerTaskCycleComleteEvent const &);
template void BSTEventSource<BSTaskManagerWaitAction>::Notify(BSTaskManagerWaitAction const &);
template void BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1>::Sync(BSIntToType<1>);
template bool BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1>::TryAdd(IOTask *);
template BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *> BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<IOManager::DBEntry> BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *> BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTaskManagerWaitAction> *> BSTArray<BSTEventSink<BSTaskManagerWaitAction> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<IOManager::DBEntry> BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>::end();
