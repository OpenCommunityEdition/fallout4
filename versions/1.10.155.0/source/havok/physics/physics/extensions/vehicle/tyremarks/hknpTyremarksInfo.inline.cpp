// The inline functions and templates of headers that the original's compiler wrote out for hknpTyremarksInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpTyremarksWheel;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void hkArrayUtil::construct<hknpTyremarksWheel *>(hknpTyremarksWheel **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpTyremarkPoint>(hknpTyremarkPoint *, int, hknpTyremarkPoint const &, hkTrait::TraitBool<0>);
template hknpTyremarkPoint const * hkAddByteOffsetConst<hknpTyremarkPoint>(hknpTyremarkPoint const *, __int64);
template hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpTyremarkPoint, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpTyremarksWheel *>::hkArrayBase();
template hkArrayBase<hknpTyremarkPoint>::hkArrayBase();
template hknpTyremarksWheel *& hkArrayBase<hknpTyremarksWheel *>::operator[](int);
template hknpTyremarksWheel *const & hkArrayBase<hknpTyremarksWheel *>::operator[](int) const;
template hknpVehicleData::WheelComponentParams & hkArrayBase<hknpVehicleData::WheelComponentParams>::operator[](int);
template hknpVehicleInstance::WheelInfo const & hkArrayBase<hknpVehicleInstance::WheelInfo>::operator[](int) const;
template hknpTyremarkPoint & hkArrayBase<hknpTyremarkPoint>::operator[](int);
template hknpTyremarkPoint const & hkArrayBase<hknpTyremarkPoint>::operator[](int) const;
template void hkArrayBase<hknpTyremarkPoint>::_pushBack(hkMemoryAllocator &, hknpTyremarkPoint const &);
template hkResult hkArrayBase<hknpTyremarksWheel *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpTyremarksWheel *>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hknpTyremarksWheel *>::getSize() const;
template void hkArray<hknpTyremarkPoint, hkContainerHeapAllocator>::pushBack(hknpTyremarkPoint const &);
template void hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator>::setSize(int);
