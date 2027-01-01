// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppDefaultAssembler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpMoppAssembler;
class __declspec(dllexport) hkpMoppCodeGenerator;
class __declspec(dllexport) hkpMoppDefaultAssembler;
class __declspec(dllexport) hkpMoppAssemblerNodeInfo;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;






template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)3>(hkSimdFloat32 const &);


template hkFixedArray<unsigned char>::hkFixedArray();
template hkLocalBuffer<unsigned char>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned char *>::hkPadSpu();


template hkLocalBuffer<unsigned char>::~hkLocalBuffer();
template void hkPadSpu<unsigned char *>::operator=(unsigned char *);





template struct EmitConversion<hkPadSpu<unsigned char *>, unsigned char *>;




template void hkArrayBase<unsigned int>::_insertAt(hkMemoryAllocator &, int, unsigned int const *, int);

template void hkArrayBase<unsigned int>::_spliceInto(hkMemoryAllocator &, int, int, unsigned int const *, int);
template unsigned char * hkFixedArray<unsigned char>::begin();






template void hkArray<unsigned int, hkContainerHeapAllocator>::insertAt(int, unsigned int const *, int);
template unsigned char * hkPadSpu<unsigned char *>::val() const;
