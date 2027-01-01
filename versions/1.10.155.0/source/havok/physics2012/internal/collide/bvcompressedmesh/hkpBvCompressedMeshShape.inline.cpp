// The inline functions and templates of headers that the original's compiler wrote out for hkpBvCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexVerticesShape;
class __declspec(dllexport) hkpCylinderShape;
class __declspec(dllexport) hkpTriangleShape;
class __declspec(dllexport) hkpConvexShape;
class __declspec(dllexport) hkpSphereRepShape;
class __declspec(dllexport) hkpCdBody;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkFourTransposedPointsf;
struct __declspec(dllexport) hkcdRay;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastcollectoroutput.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastoutput.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdray.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;






































































































template unsigned char * hkAddByteOffset<unsigned char>(unsigned char *, __int64);







template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)4>(hkSimdFloat32 const &);






template hkPadSpu<unsigned int *>::hkPadSpu();




template void hkPadSpu<unsigned int *>::operator=(unsigned int *);


template struct EmitConversion<hkPadSpu<unsigned int *>, unsigned int *>;

template hkArray<unsigned int, hkContainerHeapAllocator> * hkPadSpu<hkArray<unsigned int, hkContainerHeapAllocator> *>::operator->() const;









template int hkThreadLocalData<int>::getData() const;


template hkBool hkArrayBase<hkStringPtr>::isEmpty() const;

template void hkArrayBase<hkFourTransposedPointsf>::setDataAutoFree(hkFourTransposedPointsf *, int, int);
