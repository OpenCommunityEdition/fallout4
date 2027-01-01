// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultBrake.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleBrake;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics/physics/extensions/vehicle/brake/default/hknpvehicledefaultbrake.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase();
template hknpVehicleDefaultBrake::WheelBrakingProperties & hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::operator[](int);
