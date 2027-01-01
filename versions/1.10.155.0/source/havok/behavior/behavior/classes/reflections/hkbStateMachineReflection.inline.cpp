// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachineReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbStateMachine;

#include <new>
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkArray<hkbStateListener *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbEventProperty, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbStateListener *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventProperty>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbStateMachine::EventPropertyArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbStateMachine::TransitionInfoArray>::hkRefPtr(hkFinishLoadedObjectFlag);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbStateMachine::ActiveTransitionInfo(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbStateMachine::DelayedTransitionInfo(a0); }
void EmitCall3(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbStateMachine::EventPropertyArray(a0); }
void EmitCall4(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbStateMachine::ProspectiveTransitionInfo(a0); }
void EmitCall5(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbStateMachine::TransitionInfoReference(a0); }
#pragma inline_depth()
