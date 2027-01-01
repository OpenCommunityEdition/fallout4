// The inline functions and templates of headers that the original's compiler wrote out for hclStandardLinkSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclCompressibleLinkConstraintSet;
class __declspec(dllexport) hclCompressibleLinkConstraintSetMx;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::construct<hclCompressibleLinkConstraintSetMx::Batch>(hclCompressibleLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclCompressibleLinkConstraintSet::Link>(hclCompressibleLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclCompressibleLinkConstraintSetMx::Single>(hclCompressibleLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<4, 2>(void *, void const *);

template hclCompressibleLinkConstraintSetMx::Batch & hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::operator[](int);
template hclCompressibleLinkConstraintSet::Link & hkArrayBase<hclCompressibleLinkConstraintSet::Link>::operator[](int);
template hclCompressibleLinkConstraintSetMx::Single & hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::operator[](int);
template hkResult hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclCompressibleLinkConstraintSet::Link>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclCompressibleLinkConstraintSet::Link>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::_setSize(hkMemoryAllocator &, int);
template hkBool hkArrayBase<hkBool>::isEmpty() const;

template void hkArray<hclCompressibleLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclCompressibleLinkConstraintSet::Link, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclCompressibleLinkConstraintSetMx::Single, hkContainerHeapAllocator>::setSize(int);
