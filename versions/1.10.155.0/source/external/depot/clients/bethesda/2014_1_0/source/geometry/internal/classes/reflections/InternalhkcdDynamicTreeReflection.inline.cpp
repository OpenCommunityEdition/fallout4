// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdDynamicTreeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorage32; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorageInt16; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStoragePtr; }

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkcdDynamicTree::CodecInt16>(hkcdDynamicTree::CodecInt16 *, int, hkTrait::TraitBool<1>);
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::DefaultDynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::DefaultDynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::DefaultDynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecInt16>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkArray<hkcdDynamicTree::CodecInt16, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdDynamicTree::CodecInt16>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdDynamicTree::CodecRawUint>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdDynamicTree::CodecRawUlong>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::~DefaultDynamicStorage();
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecInt16>::~DynamicStorage();
template hkArray<hkcdDynamicTree::CodecInt16, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdDynamicTree::CodecInt16>::~hkArrayBase();
template void hkArrayBase<hkcdDynamicTree::CodecInt16>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::CodecInt16>::clear();
template void hkArray<hkcdDynamicTree::CodecInt16, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkcdDynamicTree::CodecInt16>::getCapacity() const;
