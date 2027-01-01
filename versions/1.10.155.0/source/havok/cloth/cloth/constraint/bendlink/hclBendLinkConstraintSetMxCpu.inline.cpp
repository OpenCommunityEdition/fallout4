// The inline functions and templates of headers that the original's compiler wrote out for hclBendLinkConstraintSetMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
template void hkArrayUtil::construct<hkMxVectorf<4>>(hkMxVectorf<4> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMxVectorf<4>>(hkMxVectorf<4> *, int, hkTrait::TraitBool<0>);
template void hkMxVectorf<4>::dot<3>(hkMxVectorf<4> const &, hkMxRealf<4> &) const;
template void hkMxVectorf<4>::gather<16>(hkVector4f const *__restrict, unsigned short const *);
template hclBendLinkConstraintSetMx::Batch const * hkAddByteOffsetConst<hclBendLinkConstraintSetMx::Batch>(hclBendLinkConstraintSetMx::Batch const *, __int64);
template hkMxVectorf<4> * hkAllocateStack<hkMxVectorf<4>>(int, char const *);
template void hkDeallocateStack<hkMxVectorf<4>>(hkMxVectorf<4> *, int);
template void hkMxVectorf<4>::load<4>(float const *);
template void hkMxVectorf<4>::scatter<16>(hkVector4f *, unsigned short const *) const;
template hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMxVectorf<4>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBendLinkConstraintSetMx::Batch>::hkArrayBase();
template hkArrayBase<hclBendLinkConstraintSetMx::Single>::hkArrayBase();
template hkArrayBase<hkMxVectorf<4>>::hkArrayBase();
template hkLocalArray<hkMxVectorf<4>>::hkLocalArray(int);
template hkArray<hkMxVectorf<4>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMxVectorf<4>>::~hkArrayBase();
template hkLocalArray<hkMxVectorf<4>>::~hkLocalArray();
template hkMxVectorf<4> & hkArrayBase<hkMxVectorf<4>>::operator[](int);
template void hkArrayBase<hkMxVectorf<4>>::_clearAndDeallocate(hkMemoryAllocator &);
template hclBendLinkConstraintSetMx::Batch const * hkArrayBase<hclBendLinkConstraintSetMx::Batch>::begin() const;
template hkMxVectorf<4> * hkArrayBase<hkMxVectorf<4>>::begin();
template void hkArrayBase<hkMxVectorf<4>>::clear();
template void hkArray<hkMxVectorf<4>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMxVectorf<4>>::getCapacity() const;
template int hkArrayBase<hclBendLinkConstraintSetMx::Batch>::getSize() const;
template void hkArrayBase<hkMxVectorf<4>>::setSizeUnchecked(int);
template void hkMxVectorf<4>::setSqrtInverse(hkMxVectorf<4> const &);
template hkBool hkLocalArray<hkMxVectorf<4>>::wasReallocated() const;
