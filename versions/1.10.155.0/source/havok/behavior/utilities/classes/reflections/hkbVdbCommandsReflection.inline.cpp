// The inline functions and templates of headers that the original's compiler wrote out for hkbVdbCommandsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbVariableInfo::VariableType, unsigned char>::hkEnum<hkbVariableInfo::VariableType, unsigned char>();
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::~hkArrayBase<hkRefPtr<hkbBehaviorGraph>>();
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::clear();
template void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::getCapacity() const;
