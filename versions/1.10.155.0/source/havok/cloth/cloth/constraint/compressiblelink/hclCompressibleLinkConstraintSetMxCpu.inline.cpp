// The inline functions and templates of headers that the original's compiler wrote out for hclCompressibleLinkConstraintSetMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
template hclCompressibleLinkConstraintSetMx::Batch const * hkAddByteOffsetConst<hclCompressibleLinkConstraintSetMx::Batch>(hclCompressibleLinkConstraintSetMx::Batch const *, __int64);
template hkArray<hclCompressibleLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray();
template hkArray<hclCompressibleLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::hkArrayBase();
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::hkArrayBase();
template hclCompressibleLinkConstraintSetMx::Batch const * hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::begin() const;
template int hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::getSize() const;
