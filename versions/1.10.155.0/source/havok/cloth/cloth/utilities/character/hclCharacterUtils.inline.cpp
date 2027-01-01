// The inline functions and templates of headers that the original's compiler wrote out for hclCharacterUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned int (*phkBitFieldImpl_op_or)(unsigned int, unsigned int) = &hkBitFieldImpl::op_or;
void (*phkBitFieldImpl_inplaceBitwiseOp_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_unsigned_int___cdecl_unsigned_int_unsigned_int)(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, const hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, unsigned int (*)(unsigned int, unsigned int)) = &hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, unsigned int (__cdecl*)(unsigned int, unsigned int)>;
template unsigned __int64 hkPointerMap<hclCollidable const *, hclCollidable const *, hkContainerHeapAllocator>::StoreCast<hclCollidable const *>(hclCollidable const *);
template hclSimClothInstance::ConstraintInstanceData const & hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::operator[](int) const;
template unsigned __int64 hkPointerMapCast<hclCollidable const *, unsigned __int64>::StoreCast(hclCollidable const *);
template unsigned int hkPointerMap<hclCollidable const *, hclCollidable const *, hkContainerHeapAllocator>::insert(hclCollidable const *, hclCollidable const *);
