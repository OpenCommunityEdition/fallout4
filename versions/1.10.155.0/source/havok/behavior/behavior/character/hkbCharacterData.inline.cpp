// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkbVariableInfo>(hkbVariableInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::hkArray<hkbVariableInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbVariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbVariableInfo>::hkArrayBase<hkbVariableInfo>();
template hkEnum<hkbRoleAttribute::Role, short>::hkEnum<hkbRoleAttribute::Role, short>();
template hkEnum<hkbVariableInfo::VariableType, signed char>::hkEnum<hkbVariableInfo::VariableType, signed char>();
template hkFlags<hkbRoleAttribute::RoleFlags, short>::hkFlags<hkbRoleAttribute::RoleFlags, short>();
template hkArray<hkbVariableInfo, hkContainerHeapAllocator>::~hkArray<hkbVariableInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbVariableInfo>::~hkArrayBase<hkbVariableInfo>();
template void hkEnum<hkbRoleAttribute::Role, short>::operator=(hkbRoleAttribute::Role);
template void hkEnum<hkbVariableInfo::VariableType, signed char>::operator=(hkbVariableInfo::VariableType);
template void hkArrayBase<hkbVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableInfo>::clear();
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
