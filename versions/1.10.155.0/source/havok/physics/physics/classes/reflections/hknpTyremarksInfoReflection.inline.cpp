// The inline functions and templates of headers that the original's compiler wrote out for hknpTyremarksInfoReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpTyremarkPoint;
class __declspec(dllexport) hknpTyremarksWheel;
class __declspec(dllexport) hknpTyremarksInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hknpTyremarksWheel *>(hknpTyremarksWheel **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpTyremarkPoint>(hknpTyremarkPoint *, int, hkTrait::TraitBool<0>);
template hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpTyremarkPoint, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpTyremarksWheel *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpTyremarkPoint>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpTyremarkPoint, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpTyremarksWheel *>::~hkArrayBase();
template hkArrayBase<hknpTyremarkPoint>::~hkArrayBase();
template void hkArrayBase<hknpTyremarksWheel *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpTyremarkPoint>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpTyremarksWheel *>::clear();
template void hkArrayBase<hknpTyremarkPoint>::clear();
template void hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpTyremarkPoint, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpTyremarksWheel *>::getCapacity() const;
template int hkArrayBase<hknpTyremarkPoint>::getCapacity() const;
