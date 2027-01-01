// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultSuspensionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleDefaultSuspension;
class __declspec(dllexport) hknpVehicleSuspension;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/suspension/default/hknpvehicledefaultsuspension.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hknpVehicleSuspension::SuspensionWheelParameters>(hknpVehicleSuspension::SuspensionWheelParameters *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters *, int, hkTrait::TraitBool<0>);
template hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::~hkArrayBase();
template hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::~hkArrayBase();
template void hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::clear();
template void hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::clear();
template void hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::getCapacity() const;
template int hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::getCapacity() const;
