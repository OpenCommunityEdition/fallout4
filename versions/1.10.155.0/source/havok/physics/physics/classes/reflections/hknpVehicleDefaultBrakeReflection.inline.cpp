// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultBrakeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleDefaultBrake;
class __declspec(dllexport) hknpVehicleBrake;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/brake/default/hknpvehicledefaultbrake.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hknpVehicleDefaultBrake::WheelBrakingProperties>(hknpVehicleDefaultBrake::WheelBrakingProperties *, int, hkTrait::TraitBool<0>);
template hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>::~hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>();
template hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::~hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>();
template void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::clear();
template void hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::getCapacity() const;
