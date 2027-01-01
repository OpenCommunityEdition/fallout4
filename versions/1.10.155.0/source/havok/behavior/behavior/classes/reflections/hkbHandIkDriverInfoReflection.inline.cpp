// The inline functions and templates of headers that the original's compiler wrote out for hkbHandIkDriverInfoReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbHandIkDriverInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkbHandIkDriverInfo::Hand>(hkbHandIkDriverInfo::Hand *, int, hkTrait::TraitBool<0>);
template hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbHandIkDriverInfo::Hand>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>::hkEnum();
template hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbHandIkDriverInfo::Hand>::~hkArrayBase();
template void hkArrayBase<hkbHandIkDriverInfo::Hand>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbHandIkDriverInfo::Hand>::clear();
template void hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbHandIkDriverInfo::Hand>::getCapacity() const;
