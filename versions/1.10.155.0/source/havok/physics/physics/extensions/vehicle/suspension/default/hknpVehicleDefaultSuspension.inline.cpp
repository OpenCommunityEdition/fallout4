// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultSuspension.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/extensions/vehicle/suspension/default/hknpvehicledefaultsuspension.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hknpVehicleSuspension::SuspensionWheelParameters & hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::operator[](int);
template hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters & hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::operator[](int);
