// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
unsigned int (*phkMath_intInRange)(int, int, int) = &hkMath::intInRange;
unsigned int (*phkBitFieldImpl_op_and)(unsigned int, unsigned int) = &hkBitFieldImpl::op_and;
unsigned int (*phkBitFieldImpl_op_or)(unsigned int, unsigned int) = &hkBitFieldImpl::op_or;
void (*phkBitFieldImpl_inplaceBitwiseOp_hkBitFieldInplaceStorage_8_hkBitFieldInplaceStorage_8_unsigned_int___cdecl_unsigned_int_unsigned_int)(hkBitFieldBase<hkBitFieldInplaceStorage<8> > &, const hkBitFieldBase<hkBitFieldInplaceStorage<8> > &, unsigned int (*)(unsigned int, unsigned int)) = &hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldInplaceStorage<8>, hkBitFieldInplaceStorage<8>, unsigned int (__cdecl*)(unsigned int, unsigned int)>;
template void hkBitFieldBase<hkBitFieldInplaceStorage<8>>::andWith<hkBitFieldInplaceStorage<8>>(hkBitFieldBase<hkBitFieldInplaceStorage<8>> const &);
template void hkArrayUtil::construct<hkQsTransformf>(hkQsTransformf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkBool>(hkBool *, int, hkBool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);
template hkBool * hkAllocateStack<hkBool>(int, char const *);
template void hkDeallocateStack<hkBool>(hkBool *, int);
template void hkBitFieldBase<hkBitFieldInplaceStorage<8>>::orWith<hkBitFieldInplaceStorage<8>>(hkBitFieldBase<hkBitFieldInplaceStorage<8>> const &);
template void hkVector4f::setSqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>(hkVector4f const &);
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkBool>::hkArrayBase();
template hkBitFieldBase<hkBitFieldInplaceStorage<8>>::hkBitFieldBase(int, hkBitFieldValue::Initialized);
template hkBitFieldInplaceStorage<8>::hkBitFieldInplaceStorage(int, int);
template hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>>::hkBitFieldStorage(int, int);
template hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceBitField<256>::hkInplaceBitField();
template hkLocalArray<hkBool>::hkLocalArray(int);
template hkArray<hkBool, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkBool>::~hkArrayBase();
template hkBitFieldBase<hkBitFieldInplaceStorage<8>>::~hkBitFieldBase();
template hkBitFieldInplaceStorage<8>::~hkBitFieldInplaceStorage();
template hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>>::~hkBitFieldStorage();
template hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkBool>::~hkLocalArray();
template hkArray<unsigned int, hkContainerHeapAllocator> & hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::operator=(hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> const &);
template hkBool & hkArrayBase<hkBool>::operator[](int);
template void hkArrayBase<hkBool>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkBool>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkQsTransformf>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<short>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int, hkBool const &);
template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator &, int);
template unsigned int * hkBitFieldBase<hkBitFieldInplaceStorage<8>>::accessWords();
template void hkBitFieldBase<hkBitFieldInplaceStorage<8>>::assignAll(int);
template void hkArrayBase<hkBool>::clear();
template void hkArray<hkBool, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkBool>::getCapacity() const;
template int hkBitFieldBase<hkBitFieldInplaceStorage<8>>::getNumWords() const;
template int hkBitFieldBase<hkBitFieldInplaceStorage<8>>::getOffset() const;
template int hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>>::getOffset() const;
template int hkBitFieldBase<hkBitFieldInplaceStorage<8>>::getSize() const;
template int hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>>::getSize() const;
template unsigned int const * hkBitFieldBase<hkBitFieldInplaceStorage<8>>::getWords() const;
template void hkArray<short, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int, hkBool const &);
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkBool>::wasReallocated() const;
