// The inline functions and templates of headers that the original's compiler wrote out for hkInertiaTensorComputer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkTransformf;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix3util.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMassElement>(hkMassElement *, int, hkMassElement const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template void hkSimdFloat32::div<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
template hkSimdFloat32 const hkSimdFloat32::getConstant<5>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<53>();
template hkMassElement const * hkAddByteOffsetConst<hkMassElement>(hkMassElement const *, __int64);
template hkSimdFloat32 const hkVector4f::length<3, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &, hkSimdFloat32 const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4097>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4643>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8483>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8721>(hkVector4f const &);
template void hkVector4f::setSelect<9>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setSelect<10>(hkVector4f const &, hkVector4f const &);
template struct Emit<void (hkVector4f::*)(const hkVector4f &, const hkVector4f &), &hkVector4f::setSelect<12>>;
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template hkArray<hkSimdFloat32, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkSimdFloat32>::hkArrayBase();
template hkInplaceArray<hkMassElement, 1, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkSimdFloat32, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkSimdFloat32>::~hkArrayBase();
template hkInplaceArray<hkMassElement, 1, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::~hkInplaceArray();
template hkGeometry::Triangle const & hkArrayBase<hkGeometry::Triangle>::operator[](int) const;
template hkMassElement const & hkArrayBase<hkMassElement>::operator[](int) const;
template hkSimdFloat32 & hkArrayBase<hkSimdFloat32>::operator[](int);
template void hkArrayBase<hkSimdFloat32>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator &, hkMassElement const &);
template hkResult hkArrayBase<hkSimdFloat32>::_reserve(hkMemoryAllocator &, int);
template void hkMatrix3UtilImpl<float>::_setDiagonal(hkSimdFloat32 const &, hkMatrix3f &);
template void hkMatrix3UtilImpl<float>::_setDiagonalOnly(hkVector4f const &, hkMatrix3f &);
template void hkArrayBase<hkGeometry::Triangle>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkSimdFloat32>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkSimdFloat32>::clear();
template void hkArray<hkSimdFloat32, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkSimdFloat32>::getCapacity() const;
template int hkArrayBase<hkMassElement>::getSize() const;
template void hkArray<hkMassElement, hkContainerHeapAllocator>::pushBack(hkMassElement const &);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkSimdFloat32, hkContainerHeapAllocator>::setSize(int);
