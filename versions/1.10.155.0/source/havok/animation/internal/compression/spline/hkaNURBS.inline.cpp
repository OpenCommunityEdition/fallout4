// The inline functions and templates of headers that the original's compiler wrote out for hkaNURBS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/animation/internal/compression/spline/hkanurbs.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
float (*phkMath_ceil)(const float) = &hkMath::ceil;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hkaNURBS::Point * hkMemoryAllocator::_bufAlloc<hkaNURBS::Point>(int &);
template void hkArrayUtil::destruct<hkaNURBS::Point>(hkaNURBS::Point *, int, hkTrait::TraitBool<0>);
template hkArray<int, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::hkArray();
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray(int, hkBool const &);
template hkArrayBase<hkaNURBS::Point>::hkArrayBase();
template hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaNURBS::Point>::~hkArrayBase();
template hkaNURBS::Point & hkArrayBase<hkaNURBS::Point>::operator[](int);
template hkaNURBS::Point const & hkArrayBase<hkaNURBS::Point>::operator[](int) const;
template void hkArrayBase<hkaNURBS::Point>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkaNURBS::Point>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkaNURBS::Point>::_setDataUnchecked(hkaNURBS::Point *, int, int);
template void hkArrayBase<hkBool>::_setDataUnchecked(hkBool *, int, int);
template void hkArrayBase<hkaNURBS::Point>::clear();
template void hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaNURBS::Point>::getCapacity() const;
template int hkArrayBase<hkaNURBS::Point>::getSize() const;
template void hkArrayBase<int>::removeAtAndCopy(int);
template void hkArray<float, hkContainerHeapAllocator>::swap(hkArray<float, hkContainerHeapAllocator> &);
template void hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::swap(hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
