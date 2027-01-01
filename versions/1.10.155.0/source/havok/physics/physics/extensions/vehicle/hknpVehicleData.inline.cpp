// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpVehicleFrictionDescription;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<signed char>(signed char *, int, hkTrait::TraitBool<1>);
template hkArray<hknpVehicleData::WheelComponentParams, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleData::WheelComponentParams>::hkArrayBase();
template signed char & hkArrayBase<signed char>::operator[](int);
template hknpVehicleSuspension::SuspensionWheelParameters const & hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::operator[](int) const;
template hkResult hkArrayBase<signed char>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<signed char>::_setSize(hkMemoryAllocator &, int);
template void hkArray<signed char, hkContainerHeapAllocator>::setSize(int);

template hkArray<signed char, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<signed char>::hkArrayBase();
template int hkArrayBase<signed char>::getSize() const;
