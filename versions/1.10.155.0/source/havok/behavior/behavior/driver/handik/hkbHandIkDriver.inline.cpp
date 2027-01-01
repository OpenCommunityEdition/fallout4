// The inline functions and templates of headers that the original's compiler wrote out for hkbHandIkDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkbHandle;
class __declspec(dllexport) hkbHandIkDriver;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontroldata.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriver.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template void hkArrayUtil::construct<hkbHandIkDriver::InternalHandData>(hkbHandIkDriver::InternalHandData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbHandIkDriver::InternalHandData>(hkbHandIkDriver::InternalHandData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbHandIkDriver::InternalHandData>::hkArrayBase();
template hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbHandIkDriver::InternalHandData>::~hkArrayBase();
template void hkRefPtr<hkReferencedObject>::operator=(hkRefPtr<hkReferencedObject> const &);
template hkBool hkEnum<hkbHandIkControlData::HandleChangeMode, signed char>::operator==(hkbHandIkControlData::HandleChangeMode) const;
template hkbHandIkDriverInfo::Hand const & hkArrayBase<hkbHandIkDriverInfo::Hand>::operator[](int) const;
template hkbHandIkDriver::InternalHandData & hkArrayBase<hkbHandIkDriver::InternalHandData>::operator[](int);
template void hkArrayBase<hkbHandIkDriver::InternalHandData>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbHandIkDriver::InternalHandData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbHandIkDriver::InternalHandData>::_setSize(hkMemoryAllocator &, int);
template hkbHandIkDriver::InternalHandData * hkArrayBase<hkbHandIkDriver::InternalHandData>::begin();
template void hkArrayBase<hkbHandIkDriver::InternalHandData>::clear();
template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbHandIkDriver::InternalHandData>::getCapacity() const;
template int hkArrayBase<hkbHandIkDriverInfo::Hand>::getSize() const;
template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::setSize(int);
