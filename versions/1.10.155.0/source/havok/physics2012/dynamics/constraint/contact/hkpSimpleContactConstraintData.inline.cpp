// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleContactConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::constructWithCopy<hkpConstraintAtom *>(hkpConstraintAtom **, int, hkpConstraintAtom *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkpConstraintAtom *>(hkpConstraintAtom **, int, hkTrait::TraitBool<1>);

template hkArray<hkpConstraintAtom *, hkContainerHeapAllocator>::hkArray(hkpConstraintAtom **, int, int);
template hkArrayBase<hkpConstraintAtom *>::hkArrayBase(hkpConstraintAtom **, int, int);
template hkInplaceArray<unsigned char, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkpConstraintAtom *, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkpConstraintAtom *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpConstraintAtom *>::~hkArrayBase();
template hkInplaceArray<hkpConstraintAtom *, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkpConstraintAtom *& hkArrayBase<hkpConstraintAtom *>::operator[](int);
template void hkArrayBase<hkpConstraintAtom *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpConstraintAtom *>::_pushBack(hkMemoryAllocator &, hkpConstraintAtom *const &);
template void hkArrayBase<hkpConstraintAtom *>::clear();
template void hkArray<hkpConstraintAtom *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintAtom *>::getCapacity() const;
template int hkArrayBase<hkpConstraintAtom *>::getSize() const;
template void hkArray<hkpConstraintAtom *, hkContainerHeapAllocator>::pushBack(hkpConstraintAtom *const &);
