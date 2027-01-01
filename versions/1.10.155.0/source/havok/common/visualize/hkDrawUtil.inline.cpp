// The inline functions and templates of headers that the original's compiler wrote out for hkDrawUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDrawUtil;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::destruct<hkLocalFrame const *>(hkLocalFrame const **, int, hkTrait::TraitBool<1>);
template hkArray<hkLocalFrame const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkLocalFrame const *>::hkArrayBase();
template hkArray<hkLocalFrame const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkLocalFrame const *>::~hkArrayBase();
template hkLocalFrame const *& hkArrayBase<hkLocalFrame const *>::operator[](int);
template void hkArrayBase<hkLocalFrame const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDisplayGeometry *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkLocalFrame const *>::clear();
template void hkArray<hkLocalFrame const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkLocalFrame const *>::getSize() const;
template void hkArray<hkLocalFrame const *, hkContainerHeapAllocator>::pushBack(hkLocalFrame const *const &);
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::setSize(int);
