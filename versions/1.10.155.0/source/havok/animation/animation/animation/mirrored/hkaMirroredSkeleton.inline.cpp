// The inline functions and templates of headers that the original's compiler wrote out for hkaMirroredSkeleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPose;
class __declspec(dllexport) hkaMirroredSkeleton;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkaMirroredSkeleton const * hkaAnimation::DataChunk::getPtr<hkaMirroredSkeleton>() const;
template short * hkAlignedAllocate<short>(int, int, int);
template hkQuaternionf * hkAlignedAllocate<hkQuaternionf>(int, int, int);
template void hkAlignedDeallocate<short>(short *);
template void hkAlignedDeallocate<hkQuaternionf>(hkQuaternionf *);
template void hkaAnimation::DataChunk::setArray<short>(short const *, unsigned int);
template void hkaAnimation::DataChunk::setArray<hkaSkeleton::Partition>(hkaSkeleton::Partition const *, unsigned int);
template void hkaAnimation::DataChunk::setArray<hkQuaternionf>(hkQuaternionf const *, unsigned int);
template void hkaAnimation::DataChunk::setObject<hkaMirroredSkeleton>(hkaMirroredSkeleton const *);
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
template struct Emit<void (hkaAnimation::DataChunk::*)(const unsigned char *, unsigned int), &hkaAnimation::DataChunk::setRaw>;
