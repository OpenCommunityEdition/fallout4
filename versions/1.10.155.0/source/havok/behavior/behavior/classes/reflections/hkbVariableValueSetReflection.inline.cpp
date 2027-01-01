// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableValueSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableValueSet;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbVariableValue, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbVariableValue>::hkArrayBase(hkFinishLoadedObjectFlag);
