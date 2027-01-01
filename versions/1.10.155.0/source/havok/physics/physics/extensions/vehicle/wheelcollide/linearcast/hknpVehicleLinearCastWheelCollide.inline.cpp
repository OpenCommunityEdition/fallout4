// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleLinearCastWheelCollide.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hknpVehicleLinearCastWheelCollide::WheelState>(hknpVehicleLinearCastWheelCollide::WheelState *, int, hkTrait::TraitBool<0>);
template hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::hkArrayBase();
template hknpVehicleLinearCastWheelCollide::WheelState & hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::operator[](int);
template hknpVehicleLinearCastWheelCollide::WheelState const & hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::operator[](int) const;
template hkResult hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::getSize() const;
template void hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator>::setSize(int);
