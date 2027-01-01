// The inline functions and templates of headers that the original's compiler wrote out for hkpEntityAabbUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;




template void hkIntVector::setComponent<3>(int);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)4131>(hkIntVector const &);
template void hkIntVector::store<1, (hkMathIoMode)1>(unsigned int *) const;
template hkFixedArray<hkAabbUint32>::hkFixedArray();

template hkLocalBuffer<hkAabbUint32>::hkLocalBuffer(int, char const *);

template hkPadSpu<hkAabbUint32 *>::hkPadSpu();

template hkPadSpu<hkMotionState const *>::hkPadSpu();
template hkLocalBuffer<hkAabbUint32>::~hkLocalBuffer();

template void hkPadSpu<hkAabbUint32 *>::operator=(hkAabbUint32 *);

template struct EmitConversion<hkPadSpu<hkAabbUint32 *>, hkAabbUint32 *>;

template hkMotionState const * hkPadSpu<hkMotionState const *>::operator->() const;
template unsigned int * hkFixedArray<unsigned int>::begin();
template hkAabbUint32 * hkFixedArray<hkAabbUint32>::begin();

template hkAabbUint32 * hkPadSpu<hkAabbUint32 *>::val() const;

