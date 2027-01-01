// The inline functions and templates of headers that the original's compiler wrote out for hkbManualSelectorGeneratorInternalStateReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbManualSelectorGeneratorInternalState;

#include "havok/behavior/behavior/generator/manualselector/hkbmanualselectorgeneratorinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
