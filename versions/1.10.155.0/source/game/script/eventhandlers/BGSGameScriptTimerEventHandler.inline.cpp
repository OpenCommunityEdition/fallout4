// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptTimerEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"

template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::ConstructItems<GameScript::TimerEventHandler::WaitingTimer const &>(unsigned int, unsigned int, GameScript::TimerEventHandler::WaitingTimer const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[18]>(char const (&)[18], BSScript::ErrorLogger::Severity) const;
template BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::BSTArrayConstIterator(GameScript::TimerEventHandler::WaitingTimer const *);
template BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>>::BSTDefaultBinaryHeap(unsigned int);
template BSTSingletonSDM<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>();
template BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::~BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::~BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>();
template BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::~BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>();
template BSTSingletonSDM<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::~BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::~BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>();
template bool BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator!=(BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> const &) const;
template GameScript::TimerEventHandler::WaitingTimer & BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::operator[](unsigned int);
template GameScript::TimerEventHandler::WaitingTimer const & BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator*() const;
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> & BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer>::operator++();
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, unsigned int, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(unsigned int, float) const;
template unsigned int BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Add(GameScript::TimerEventHandler::WaitingTimer const &);
template unsigned int BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Clear(bool);
template void BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::ClearImpl(bool);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template GameScript::TimerEventHandler::WaitingTimer const & BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PeekImpl(GameScript::TimerEventHandler::WaitingTimer &) const;
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PopImpl();
template bool BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::PushImpl(GameScript::TimerEventHandler::WaitingTimer const &);
template unsigned int BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTArrayHeapAllocator>::QSizeImpl() const;
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveLast();
template void BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<GameScript::TimerEventHandler::WaitingTimer> BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::end() const;
