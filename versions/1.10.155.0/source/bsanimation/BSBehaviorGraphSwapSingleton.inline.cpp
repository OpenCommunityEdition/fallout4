// The inline functions and templates of headers that the original's compiler wrote out for BSBehaviorGraphSwapSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSSubGraphActivationUpdate;
class __declspec(dllexport) IBehaviorGraphSwapSingleton;
class __declspec(dllexport) IBehaviorGraphSymbolSwapSingleton;
class __declspec(dllexport) hkbSymbolIdMap;
struct __declspec(dllexport) SubgraphHandle;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbStateMachine;

#include <new>
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.local.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bssubbehaviorgraphsingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/ideferreddeleter.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/ibehaviorgraphsymbolswapsingleton.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/ibehaviorgraphswapsingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Add<int>(int);
template unsigned int BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Add<BShkbAnimationGraph *>(BShkbAnimationGraph *);
template void IDDQueueCollection::AddToQueue<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &, CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> &);
template void BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const &>(unsigned int, unsigned int, BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const &);
template unsigned int Find<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>, hkbBehaviorGraph *>(BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>> const &, hkbBehaviorGraph *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection> const &);
template unsigned int Find<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>, hkbBehaviorGraph const *>(BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>> const &, hkbBehaviorGraph const *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> &) const;
template short hkPointerMap<int, short, hkContainerHeapAllocator>::LoadCast<short>(unsigned __int64);
template int hkPointerMap<int, short, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::LoadCast<hkArray<int, hkContainerHeapAllocator> *>(unsigned __int64);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<short>(short);
template unsigned __int64 hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::StoreCast<unsigned short>(unsigned short);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<hkArray<int, hkContainerHeapAllocator> *>(hkArray<int, hkContainerHeapAllocator> *);
template unsigned __int64 hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::StoreCast<hkbStateMachine *>(hkbStateMachine *);
template unsigned __int64 hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::StoreCast<hkbStateMachine *>(hkbStateMachine *);
template int * hkMemoryAllocator::_bufAlloc<int>(int &);
template void hkArray<short, hkContainerHeapAllocator>::append<short>(hkArrayBase<short> const &);
template void hkArrayUtil::constructWithArray<short>(short *, int, short const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo *, int, hkbBehaviorGraph::StateMachineInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo *, int, hkTrait::TraitBool<0>);
template hkbBehaviorGraph::StateMachineInfo const * hkAddByteOffsetConst<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo const *, __int64);
template BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::BSTArray();
template BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::BSTArrayConstIterator(BSTEventSink<BSSubGraphActivationUpdate> *const *);
template BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::BSTArrayIterator(BSTEventSink<BSSubGraphActivationUpdate> **);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::BSTObjectArena();
template BSTSingletonSDM<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSBehaviorGraphSwapSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, 1>::BSTSmallArray();
template BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::BSTSmartPointer();
template BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>::BSTTuple(BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const &);
template BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>::BSTTuple();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::CleanupQueue();
template TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection>::FirstObjectComparisonFunctor();
template BSTLocklessQueue::ObjMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::ObjMultiProdCons();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::PtrMultiProdCons();
template QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::QueueWithOverflow();
template hkArray<int, hkContainerHeapAllocator>::hkArray(int, int const &);
template hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::hkArrayBase();
template hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<int, short, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::hkRefPtr(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::hkRefPtr(hkbBehaviorGraph::GlobalTransitionData *);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::hkRefPtr();
template hkRefPtr<SubGraphCharacterPropertySymbolMap>::hkRefPtr(hkRefPtr<SubGraphCharacterPropertySymbolMap> const &);
template hkRefPtr<SubGraphCharacterPropertySymbolMap>::hkRefPtr();
template hkRefPtr<SubGraphEventSymbolMap>::hkRefPtr(hkRefPtr<SubGraphEventSymbolMap> const &);
template hkRefPtr<SubGraphEventSymbolMap>::hkRefPtr(SubGraphEventSymbolMap *);
template hkRefPtr<SubGraphEventSymbolMap>::hkRefPtr();
template hkRefPtr<SubGraphVariableSymbolMap>::hkRefPtr(hkRefPtr<SubGraphVariableSymbolMap> const &);
template hkRefPtr<SubGraphVariableSymbolMap>::hkRefPtr();
template hkRefPtr<hkbStateMachine>::hkRefPtr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(unsigned int *, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BShkbAnimationGraph **, BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Page::Page(BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Page **&);
template BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::~BSTArrayIterator();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena();
template BSTSingletonSDM<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSBehaviorGraphSwapSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::~BSTSmartPointer();
template BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>::~BSTTuple();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::~CleanupQueue();
template BSTLocklessQueue::ObjMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::~ObjMultiProdCons();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::~ObjQueueBase();
template QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::~QueueWithOverflow();
template hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::~hkArrayBase();
template hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::~hkRefPtr();
template hkRefPtr<SubGraphCharacterPropertySymbolMap>::~hkRefPtr();
template hkRefPtr<SubGraphEventSymbolMap>::~hkRefPtr();
template hkRefPtr<SubGraphVariableSymbolMap>::~hkRefPtr();
template hkRefPtr<hkbStateMachine>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template void * hkArrayBase<short>::operator new(unsigned __int64);
template void * hkArrayBase<int>::operator new(unsigned __int64);
template void * hkPointerMap<int, short, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator new(unsigned __int64, void *);
template void hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator delete(void *, unsigned __int64);
template BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> const & BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::operator=(BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> const &);
template void hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator=(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void hkRefPtr<hkbStateMachine>::operator=(hkbStateMachine *);
template bool BSTSmartPointer<BShkbGlobalTransitionData, ::BSTSmartPointerHavokRefCount>::operator==(BShkbGlobalTransitionData const *) const;
template bool BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::operator==(hkbAnimationBindingWithTriggers const *) const;
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSSubGraphActivationUpdate> *> const &) const;
template bool BSTSmartPointer<BShkbGlobalTransitionData, ::BSTSmartPointerHavokRefCount>::operator!=(BShkbGlobalTransitionData const *) const;
template bool BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::operator!=(hkbAnimationBindingWithTriggers const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> & BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const & BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template BehaviorGraphSwapData & BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BehaviorGraphSwapData const & BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template LoadedBehavior const & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template hkbStateMachine::StateInfo *const & hkArrayBase<hkbStateMachine::StateInfo *>::operator[](int) const;
template hkbBehaviorGraph::StateMachineInfo & hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::operator[](int);
template hkbBehaviorGraph::StateMachineInfo const & hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, hkbBehaviorGraph::GlobalTransitionData *>;
template struct EmitConversion<hkRefPtr<SubGraphCharacterPropertySymbolMap>, SubGraphCharacterPropertySymbolMap *>;
template struct EmitConversion<hkRefPtr<SubGraphEventSymbolMap>, SubGraphEventSymbolMap *>;
template struct EmitConversion<hkRefPtr<SubGraphVariableSymbolMap>, SubGraphVariableSymbolMap *>;
template struct EmitConversion<hkRefPtr<hkaAnimation>, hkaAnimation *>;
template struct EmitConversion<hkRefPtr<hkaAnimationBinding>, hkaAnimationBinding *>;
template struct EmitConversion<hkRefPtr<hkbGenerator>, hkbGenerator *>;
template struct EmitConversion<hkRefPtr<hkbStateMachine>, hkbStateMachine *>;
template BShkbGlobalTransitionData * BSTSmartPointer<BShkbGlobalTransitionData, ::BSTSmartPointerHavokRefCount>::operator->() const;
template hkbAnimationBindingWithTriggers * BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>::operator->() const;
template hkbBehaviorGraph::GlobalTransitionData * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator->() const;
template hkaAnimation * hkRefPtr<hkaAnimation>::operator->() const;
template hkaAnimationBinding * hkRefPtr<hkaAnimationBinding>::operator->() const;
template hkbStateMachine * hkRefPtr<hkbStateMachine>::operator->() const;
template hkbSymbolIdMap * hkRefPtr<hkbSymbolIdMap>::operator->() const;
template BSTEventSink<BSSubGraphActivationUpdate> *& BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::operator*() const;
template unsigned int & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BShkbAnimationGraph *& BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *> & BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool TupleUtils::FirstObjectComparisonFunctor<hkbBehaviorGraph const *, SymbolMapCollection>::operator()(BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const &, hkbBehaviorGraph const *const &) const;
template hkbAnimationBindingWithTriggers * BSTSmartPointerHavokRefCount<hkbAnimationBindingWithTriggers>::Acquire(hkbAnimationBindingWithTriggers *);
template unsigned int BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::Add(BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection> const &);
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Add(unsigned int const &);
template unsigned int BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Add(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::Add(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::Add(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> *);
template unsigned int BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::AllocAndProduce(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::AllocObject();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>>>::Begin() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template bool CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::CleanNextItem();
template bool DoNothingCleanupPolicy<GlobalTransitionDataQueuePolicy>::CleanupItem(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::CleanupNow(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::Clear();
template void BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::ClearFront(bool);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::Consume();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> * BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>::Create();
template void BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>::Destroy(CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> *);
template void BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::Destroy(BSBehaviorGraphSwapSingleton *);
template void BSTArray<BSTTuple<hkbBehaviorGraph const *, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>>>::End() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::FreeObject(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>>>::GetAt(BSFixedString const &, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> &) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>>>::GetKey(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetKeyImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &) const;
template int BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::GetNumElements() const;
template int BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::GetNumQueuedElements() const;
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<hkbAnimationBindingWithTriggers * (*)(const BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> &), &GetPtr>;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> &) const;
template bool CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::HasItems() const;
template bool DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::HasItems() const;
template bool QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::HasItems() const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::InitSDM();
template unsigned int CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::ItemCount() const;
template unsigned int DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::ItemCount() const;
template unsigned int QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::ItemCount() const;
template void BSTSingletonSDM<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSBehaviorGraphSwapSingleton, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::KillSDM();
template short hkPointerMapCast<short, unsigned __int64>::LoadCast(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::LoadCast(unsigned __int64);
template void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> * BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::Next();
template void BSTEventSource<BSSubGraphActivationUpdate>::Notify(BSSubGraphActivationUpdate const &);
template char const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::PageEnd(BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Page const *);
template unsigned int const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BShkbAnimationGraph *const * BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool DoNothingPostCleanupPolicy<GlobalTransitionDataQueuePolicy>::Pop(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> &);
template bool QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::Pop(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> &);
template ProcessResult DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::PopProcessedItem(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> &);
template void CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::PostCleanup();
template bool CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::ProcessNextItem();
template ProcessResult DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::ProcessNow(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> &) const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>, hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64, 0>::Produce(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> *);
template bool CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::PumpQueue();
template bool DoNothingPostCleanupPolicy<GlobalTransitionDataQueuePolicy>::Push(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template bool DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::Push(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 64>::Push(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> const &);
template void * BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::QBuffer();
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::QEmpty() const;
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> & BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::QFront();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> & BSTSingletonSDM<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSSubBehaviorGraphSingleton & BSTSingletonSDM<BSSubBehaviorGraphSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> & BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::QInstance();
template BSSubBehaviorGraphSingleton & BSTSingletonSDMBase<BSTSDMTraits<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer<BSSubBehaviorGraphSingleton>>>::QInstance();
template CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy> *& BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer<CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>>>>::QInstancePtr();
template BSSubBehaviorGraphSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer<BSSubBehaviorGraphSingleton>>>::QInstancePtr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> * (BShkbAnimationGraph::*)() const, &BShkbAnimationGraph::QRootGlobalTransitionData>;
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::QSize() const;
template struct Emit<const BSTHashMap<unsigned short, hkbStateMachine *, BSTDefaultScatterTable> * (BShkbAnimationGraph::*)() const, &BShkbAnimationGraph::QStateMachineTemplateMap>;
template BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>>::QValue() const;
template BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount> const & BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> * (BShkbAnimationGraph::*)() const, &BShkbAnimationGraph::QVariableMap>;
template unsigned int CleanupQueue<GlobalTransitionDataQueuePolicy, ::DoNothingCleanupPolicy, ::DoNothingProcessPolicy, ::DoNothingPostCleanupPolicy>::QueueSize() const;
template unsigned int DoNothingProcessPolicy<GlobalTransitionDataQueuePolicy>::QueueSize() const;
template void BSTSmartPointerHavokRefCount<hkbAnimationBindingWithTriggers>::Release(hkbAnimationBindingWithTriggers *);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::RemoveHeadPage(bool);
template void * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256>::Reserve();
template void QueueInternals::ClearItem<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 1>::Run(hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> &);
template unsigned __int64 hkPointerMapCast<short, unsigned __int64>::StoreCast(short);
template unsigned __int64 hkPointerMapCast<unsigned short, unsigned __int64>::StoreCast(unsigned short);
template unsigned __int64 hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::StoreCast(hkArray<int, hkContainerHeapAllocator> *);
template unsigned __int64 hkPointerMapCast<hkbStateMachine *, unsigned __int64>::StoreCast(hkbStateMachine *);
template void BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 128, 0>::Sync(BSIntToType<0>);
template void hkArrayBase<short>::_append(hkMemoryAllocator &, short const *, int);
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_pushBack(hkMemoryAllocator &, hkbBehaviorGraph::StateMachineInfo const &);
template hkResult hkArrayBase<short>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<int>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_setDataUnchecked(int *, int, int);
template void hkArray<short, hkContainerHeapAllocator>::append(short const *, int);
template BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *> BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hkbStateMachine::ActiveTransitionInfo const * hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::begin() const;
template hkbBehaviorGraph::StateMachineInfo * hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::begin();
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::clear();
template void hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<BSTEventSink<BSSubGraphActivationUpdate> *> BSTArray<BSTEventSink<BSSubGraphActivationUpdate> *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::end() const;
template int * hkArrayBase<int>::end();
template hkbStateMachine::ActiveTransitionInfo const * hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::end() const;
template hkbBehaviorGraph::StateMachineInfo * hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::end();
template struct Emit<const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbStateMachine::*)(), &hkbStateMachine::getActiveTransitionInfo>;
template int hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::getCapacity() const;
template Dummy * hkPointerMap<int, short, hkContainerHeapAllocator>::getIterator() const;
template int hkPointerMap<int, short, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<int, short, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkbStateMachine::StateInfo *>::getSize() const;
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getSize() const;
template int hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::getSize() const;
template struct Emit<int (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getStateId>;
template short hkPointerMap<int, short, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getWithDefault(int, hkArray<int, hkContainerHeapAllocator> *) const;
template int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::getWithDefault(hkbStateMachine *, int) const;
template unsigned int hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::insert(unsigned short, hkbStateMachine *);
template unsigned int hkPointerMap<int, short, hkContainerHeapAllocator>::insert(int, short);
template unsigned int hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::insert(int, hkArray<int, hkContainerHeapAllocator> *);
template unsigned int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::insert(hkbStateMachine *, int);
template hkBool hkPointerMap<int, short, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::pushBack(hkbBehaviorGraph::StateMachineInfo const &);
template hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::setAndDontIncrementRefCount(hkbBehaviorGraph::GlobalTransitionData *);
template void hkRefPtr<SubGraphCharacterPropertySymbolMap>::setAndDontIncrementRefCount(SubGraphCharacterPropertySymbolMap *);
template void hkRefPtr<SubGraphEventSymbolMap>::setAndDontIncrementRefCount(SubGraphEventSymbolMap *);
template void hkRefPtr<SubGraphVariableSymbolMap>::setAndDontIncrementRefCount(SubGraphVariableSymbolMap *);
template SubGraphCharacterPropertySymbolMap * hkRefPtr<SubGraphCharacterPropertySymbolMap>::val() const;
template SubGraphEventSymbolMap * hkRefPtr<SubGraphEventSymbolMap>::val() const;
template SubGraphVariableSymbolMap * hkRefPtr<SubGraphVariableSymbolMap>::val() const;
template hkaAnimation * hkRefPtr<hkaAnimation>::val() const;
template hkaAnimationBinding * hkRefPtr<hkaAnimationBinding>::val() const;
template hkbGenerator * hkRefPtr<hkbGenerator>::val() const;
template hkbStateMachine * hkRefPtr<hkbStateMachine>::val() const;

#ifdef BETAVERSION
template bool IsInObjectArena<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTObjectArenaScrapAlloc, unsigned int, 32>(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> const &, unsigned int const &, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template bool IsInObjectArena<unsigned int, BSTObjectArenaScrapAlloc, unsigned int, 32>(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> const &, unsigned int const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, ::BSTSmartPointerHavokRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BShkbAnimationGraph *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSBehaviorGraphSwapSingleton * BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::Create();
template void BSTSingletonSDM<BSBehaviorGraphSwapSingleton, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::InitSDM();
template int hkPointerMap<int, short, hkContainerHeapAllocator>::getSize() const;
template hkBool hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::hasKey(unsigned short) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkbBehaviorGraph::GlobalTransitionData(); }
#pragma inline_depth()
