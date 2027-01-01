// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraphInternalStateReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorGraphInternalState;
class __declspec(dllexport) hkbNodeInternalStateInfo;

#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hkbNodeInternalStateInfo>>(hkRefPtr<hkbNodeInternalStateInfo> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbReferencedGeneratorSyncInfo>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::~hkArrayBase();
template void hkRefPtr<hkbNodeInternalStateInfo>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::clear();
template void hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
