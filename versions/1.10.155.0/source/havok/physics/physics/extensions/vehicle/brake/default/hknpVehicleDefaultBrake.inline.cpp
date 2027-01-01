// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultBrake.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleBrake;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/extensions/vehicle/brake/default/hknpvehicledefaultbrake.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase();
template hknpVehicleDefaultBrake::WheelBrakingProperties & hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::operator[](int);
