// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaBone;
class __declspec(dllexport) hkaSkeleton;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkArrayUtil::construct<hkaBone>(hkaBone *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpConstraintCinfo>(hknpConstraintCinfo *, int, hknpConstraintCinfo const &, hkTrait::TraitBool<0>);
template hknpConstraintCinfo const * hkAddByteOffsetConst<hknpConstraintCinfo>(hknpConstraintCinfo const *, __int64);
template short & hkArrayBase<short>::_expandOne(hkMemoryAllocator &);
template hkQsTransformf & hkArrayBase<hkQsTransformf>::_expandOne(hkMemoryAllocator &);
template hkaBone & hkArrayBase<hkaBone>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpConstraintCinfo>::_pushBack(hkMemoryAllocator &, hknpConstraintCinfo const &);
template short & hkArray<short, hkContainerHeapAllocator>::expandOne();
template hkQsTransformf & hkArray<hkQsTransformf, hkContainerHeapAllocator>::expandOne();
template hkaBone & hkArray<hkaBone, hkContainerHeapAllocator>::expandOne();
template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::pushBack(hknpConstraintCinfo const &);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
