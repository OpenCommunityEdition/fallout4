// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleLinearCastWheelCollideReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleWheelCollide;
class __declspec(dllexport) hknpVehicleLinearCastWheelCollide;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hknpVehicleLinearCastWheelCollide::WheelState>(hknpVehicleLinearCastWheelCollide::WheelState *, int, hkTrait::TraitBool<0>);
template hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hknpVehicleWheelCollide::WheelCollideType, unsigned char>::hkEnum();
template hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::~hkArrayBase();
template void hkEnum<hknpVehicleWheelCollide::WheelCollideType, unsigned char>::operator=(hknpVehicleWheelCollide::WheelCollideType);
template void hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::clear();
template void hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::getCapacity() const;
