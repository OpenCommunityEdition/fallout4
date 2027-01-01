// The inline functions and templates of headers that the original's compiler wrote out for hkVector2fUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector2f;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/util/hkvector2futil.local.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hkVector2f>(hkVector2f *, int, hkVector2f const &, hkTrait::TraitBool<1>);
template void hkVector4f::load<2, (hkMathIoMode)0>(float const *);
template float hkVector2f::normalizeWithLength<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template hkSimdFloat32 const hkVector4f::normalizeWithLength<2, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkAlgorithm::quickSort<int, hkVector2Util::IndexedLess>(int *, int, hkVector2Util::IndexedLess);
template void hkVector4f::store<2, (hkMathIoMode)0>(float *) const;
template hkFixedArray<hkVector2f>::hkFixedArray();
template hkLocalBuffer<hkVector2f>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkVector2f *>::hkPadSpu();
template hkLocalBuffer<hkVector2f>::~hkLocalBuffer();
template void hkPadSpu<hkVector2f *>::operator=(hkVector2f *);
template hkVector2f const & hkArrayBase<hkVector2f>::operator[](int) const;
template hkVector2f & hkFixedArray<hkVector2f>::operator[](int);
template struct EmitConversion<hkPadSpu<hkVector2f *>, hkVector2f *>;
template hkResult hkArrayBase<hkVector2f>::_reserveExactly(hkMemoryAllocator &, int);
template hkVector2f * hkArrayBase<hkVector2f>::begin();
template hkVector2f * hkFixedArray<hkVector2f>::begin();
template int hkArrayBase<hkVector2f>::getSize() const;
template void hkArrayBase<hkVector2f>::popBack(int);
template void hkArrayBase<hkVector2f>::pushBackUnchecked(hkVector2f const &);
template hkResult hkArray<hkVector2f, hkContainerHeapAllocator>::reserveExactly(int);
template hkVector2f * hkPadSpu<hkVector2f *>::val() const;
