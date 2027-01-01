// The inline functions and templates of headers that the original's compiler wrote out for hkaPoseMatchingUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/animation/animation/rig/hkaposematchingutility.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithCopy<hkaPoseMatchingUtility::CandidatePoseInfo>(hkaPoseMatchingUtility::CandidatePoseInfo *, int, hkaPoseMatchingUtility::CandidatePoseInfo const &, hkTrait::TraitBool<0>);
template hkaPoseMatchingUtility::CandidatePoseInfo const * hkAddByteOffsetConst<hkaPoseMatchingUtility::CandidatePoseInfo>(hkaPoseMatchingUtility::CandidatePoseInfo const *, __int64);
template hkArray<hkaPoseMatchingUtility::CandidatePoseInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::hkArrayBase();
template hkaPoseMatchingUtility::CandidatePoseInfo const & hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::operator[](int) const;
template void hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::_pushBack(hkMemoryAllocator &, hkaPoseMatchingUtility::CandidatePoseInfo const &);
template int hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::getSize() const;
template void hkArray<hkaPoseMatchingUtility::CandidatePoseInfo, hkContainerHeapAllocator>::pushBack(hkaPoseMatchingUtility::CandidatePoseInfo const &);
