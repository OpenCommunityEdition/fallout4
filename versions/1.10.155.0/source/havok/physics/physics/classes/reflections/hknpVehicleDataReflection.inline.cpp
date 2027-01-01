// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleData;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<signed char>(signed char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpVehicleData::WheelComponentParams>(hknpVehicleData::WheelComponentParams *, int, hkTrait::TraitBool<0>);
template hkArray<signed char, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpVehicleData::WheelComponentParams, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<signed char>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleData::WheelComponentParams>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<signed char, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpVehicleData::WheelComponentParams, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<signed char>::~hkArrayBase();
template hkArrayBase<hknpVehicleData::WheelComponentParams>::~hkArrayBase();
template void hkArrayBase<signed char>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleData::WheelComponentParams>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<signed char>::clear();
template void hkArrayBase<hknpVehicleData::WheelComponentParams>::clear();
template void hkArray<signed char, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpVehicleData::WheelComponentParams, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<signed char>::getCapacity() const;
template int hkArrayBase<hknpVehicleData::WheelComponentParams>::getCapacity() const;
