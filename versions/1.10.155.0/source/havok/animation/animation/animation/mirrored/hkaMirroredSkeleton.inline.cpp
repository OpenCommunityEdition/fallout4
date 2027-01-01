// The inline functions and templates of headers that the original's compiler wrote out for hkaMirroredSkeleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaMirroredSkeleton;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template short * hkAlignedAllocate<short>(int, int, int);
template hkQuaternionf * hkAlignedAllocate<hkQuaternionf>(int, int, int);
template void hkAlignedDeallocate<short>(short *);
template void hkAlignedDeallocate<hkQuaternionf>(hkQuaternionf *);
template hkStringMap<char const *, hkContainerHeapAllocator>::hkStringMap();
template hkStringMap<char const *, hkContainerHeapAllocator>::~hkStringMap();
template hkResult hkArrayBase<unsigned int>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkQsTransformf>::_reserveExactly(hkMemoryAllocator &, int);
template hkaSkeleton::Partition const * hkArrayBase<hkaSkeleton::Partition>::begin() const;
template void hkStringMap<char const *, hkContainerHeapAllocator>::clear();
template hkResult hkStringMap<char const *, hkContainerHeapAllocator>::get(char const *, char const **) const;
template void hkStringMap<char const *, hkContainerHeapAllocator>::insert(char const *, char const *);
template hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkQsTransformf, hkContainerHeapAllocator>::reserveExactly(int);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
