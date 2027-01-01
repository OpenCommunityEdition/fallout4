// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableBindingSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableBindingSet;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>::hkEnum();
template hkEnum<hkClassMember::Type, unsigned char>::hkEnum();
template hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::hkFlags();
