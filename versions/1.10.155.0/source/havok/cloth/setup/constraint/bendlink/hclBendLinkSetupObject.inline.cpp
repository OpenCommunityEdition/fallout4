// The inline functions and templates of headers that the original's compiler wrote out for hclBendLinkSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclConstraintSetSetupObject;
class __declspec(dllexport) hclBendLinkConstraintSet;
class __declspec(dllexport) hclBendLinkConstraintSetMx;
class __declspec(dllexport) hclStandardLinkConstraintSet;
class __declspec(dllexport) hclStandardLinkConstraintSetMx;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::construct<hclBendLinkConstraintSetMx::Batch>(hclBendLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclStandardLinkConstraintSetMx::Batch>(hclStandardLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBendLinkConstraintSet::Link>(hclBendLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclStandardLinkConstraintSet::Link>(hclStandardLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBendLinkConstraintSetMx::Single>(hclBendLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclStandardLinkConstraintSetMx::Single>(hclStandardLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclConstraintSet *>(hclConstraintSet **, int, hclConstraintSet *const &, hkTrait::TraitBool<1>);
















template hclBendLinkConstraintSetMx::Batch & hkArrayBase<hclBendLinkConstraintSetMx::Batch>::operator[](int);
template hclStandardLinkConstraintSetMx::Batch & hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::operator[](int);


template hclBendLinkConstraintSet::Link & hkArrayBase<hclBendLinkConstraintSet::Link>::operator[](int);
template hclStandardLinkConstraintSet::Link & hkArrayBase<hclStandardLinkConstraintSet::Link>::operator[](int);
template hclBendLinkConstraintSetMx::Single & hkArrayBase<hclBendLinkConstraintSetMx::Single>::operator[](int);
template hclStandardLinkConstraintSetMx::Single & hkArrayBase<hclStandardLinkConstraintSetMx::Single>::operator[](int);





template hkResult hkArrayBase<hclBendLinkConstraintSetMx::Batch>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBendLinkConstraintSet::Link>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclStandardLinkConstraintSet::Link>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBendLinkConstraintSetMx::Single>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclStandardLinkConstraintSetMx::Single>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendLinkConstraintSetMx::Batch>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendLinkConstraintSet::Link>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclStandardLinkConstraintSet::Link>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendLinkConstraintSetMx::Single>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclStandardLinkConstraintSetMx::Single>::_setSize(hkMemoryAllocator &, int);




template int hkArrayBase<hclConstraintSet *>::getCapacity() const;




template int hkArrayBase<hkGeometryUtils::Node>::getSize() const;
template void hkArray<hclConstraintSet *, hkContainerHeapAllocator>::pushBack(hclConstraintSet *const &);

template void hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclStandardLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclStandardLinkConstraintSetMx::Single, hkContainerHeapAllocator>::setSize(int);
