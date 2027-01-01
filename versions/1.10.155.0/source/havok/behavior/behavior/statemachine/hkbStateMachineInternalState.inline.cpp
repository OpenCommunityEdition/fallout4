// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachineInternalState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbStateMachineInternalState;

#include "havok/behavior/behavior/statemachine/hkbstatemachineinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkMemoryAllocator::_bufFree<unsigned char>(void *, int);
template void hkArrayUtil::constructWithArray<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkbStateMachine::ActiveTransitionInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbStateMachine::DelayedTransitionInfo>(hkbStateMachine::DelayedTransitionInfo *, int, hkbStateMachine::DelayedTransitionInfo const *, hkTrait::TraitBool<0>);
template hkArray<unsigned char, hkContainerHeapAllocator> & hkArray<unsigned char, hkContainerHeapAllocator>::operator=(hkArray<unsigned char, hkContainerHeapAllocator> const &);
template hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::operator=(hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> const &);
template hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator> & hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator>::operator=(hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator> const &);
template void hkArrayBase<unsigned char>::copy(unsigned char *, unsigned char const *, int);
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::copy(hkbStateMachine::ActiveTransitionInfo *, hkbStateMachine::ActiveTransitionInfo const *, int);
template void hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::copy(hkbStateMachine::DelayedTransitionInfo *, hkbStateMachine::DelayedTransitionInfo const *, int);
template hkArrayBase<unsigned char> & hkArrayBase<unsigned char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned char> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbStateMachine::ActiveTransitionInfo> & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbStateMachine::ActiveTransitionInfo> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkbStateMachine::DelayedTransitionInfo> & hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbStateMachine::DelayedTransitionInfo> const &, hkTrait::TraitBool<0>);
