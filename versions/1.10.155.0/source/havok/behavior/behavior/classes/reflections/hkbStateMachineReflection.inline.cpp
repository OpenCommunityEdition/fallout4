// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachineReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbStateListener *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbEventProperty, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbStateListener *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventProperty>::hkArrayBase(hkFinishLoadedObjectFlag);
