// The inline functions and templates of headers that the original's compiler wrote out for PapyrusOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#include "game/script/bgsgamescriptevents.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<GameScript::StatsEvent> *const &>(unsigned int, unsigned int, BSTEventSink<GameScript::StatsEvent> *const &);
template BSScript::ErrorLogger::Severity && std::forward<BSScript::ErrorLogger::Severity>(BSScript::ErrorLogger::Severity &);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator<std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>();
template BSTEventSink<BSScript::StatsEvent>::~BSTEventSink<BSScript::StatsEvent>();
template BSTEventSink<GameScript::StatsEvent>::~BSTEventSink<GameScript::StatsEvent>();
template std::_Func_base<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<BSContainer::ForEachResult (char const *, BSScript::ErrorLogger::Severity)>::~function<BSContainer::ForEachResult (char const *, BSScript::ErrorLogger::Severity)>();
template BSTEventSink<GameScript::StatsEvent> *const & BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator*() const;
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> & BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator++();
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(char const *, BSScript::ErrorLogger::Severity) const;
template unsigned int BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<GameScript::StatsEvent> *const &);
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Add(BSTPoint2<float, BSTPointDefaultOps<float>> const &);
template unsigned int BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<GameScript::StatsEvent>::RegisterSink(BSTEventSink<GameScript::StatsEvent> *);
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<GameScript::StatsEvent>::UnregisterSink(BSTEventSink<GameScript::StatsEvent> *);
template bool std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, char const *, BSScript::ErrorLogger::Severity, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::end() const;
#endif
