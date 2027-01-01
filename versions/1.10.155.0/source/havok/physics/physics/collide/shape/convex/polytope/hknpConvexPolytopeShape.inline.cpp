// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexPolytopeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpConvexPolytopeShape;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hknpMotionUtil;
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
float (*phkMath_asin)(const float) = &hkMath::asin;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_max2_int_unsigned___int64)(int, unsigned __int64) = &hkMath::max2<int, unsigned __int64>;
template hkSimdFloat32 const hkVector4f::lengthInverse<3, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template void hkMemUtil::memCpy<1>(void *, void const *, int);
template void hkVector4f::normalize<3, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>();
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(unsigned char *, int, int);
template hkArrayBase<unsigned char>::hkArrayBase(unsigned char *, int, int);
template hkInplaceArray<unsigned char, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hknpShapeMassProperties>::hkRefPtr(hknpShapeMassProperties *);
template hkRefPtr<hkgpConvexHull>::hkRefPtr();
template hkInplaceArray<unsigned char, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkRefPtr<hknpShapeMassProperties>::~hkRefPtr();
template hkRefPtr<hkgpConvexHull>::~hkRefPtr();
template void hkRefPtr<hkgpConvexHull>::operator=(hkgpConvexHull *);
template unsigned char const & hkRelArray<unsigned char>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hknpShapeMassProperties>, hknpShapeMassProperties *>;
template hknpShapeMassProperties * hkRefPtr<hknpShapeMassProperties>::operator->() const;
template hkgpConvexHull * hkRefPtr<hkgpConvexHull>::operator->() const;
template void hkArrayBase<unsigned char>::_setSize(hkMemoryAllocator &, int);
template struct Emit<hkRelArray<unsigned char> & (hknpConvexPolytopeShape::*)(), &hknpConvexPolytopeShape::accessFaceVertexIndices>;
template struct Emit<hkRelArray<hknpConvexPolytopeShape::Face> & (hknpConvexPolytopeShape::*)(), &hknpConvexPolytopeShape::accessFaces>;
template struct Emit<hkRelArray<hkVector4f> & (hknpConvexPolytopeShape::*)(), &hknpConvexPolytopeShape::accessPlanes>;
template hkVector4f & hkArrayBase<hkVector4f>::back();
template int * hkArrayBase<int>::begin();
template unsigned char const * hkRelArray<unsigned char>::begin() const;
template hknpConvexPolytopeShape::Face const * hkRelArray<hknpConvexPolytopeShape::Face>::begin() const;
template unsigned short hkFlags<hknpShape::FlagsEnum, unsigned short>::get() const;
template struct Emit<const hkRelArray<unsigned char> & (hknpConvexPolytopeShape::*)() const, &hknpConvexPolytopeShape::getFaceVertexIndices>;
template struct Emit<const hkRelArray<hknpConvexPolytopeShape::Face> & (hknpConvexPolytopeShape::*)() const, &hknpConvexPolytopeShape::getFaces>;
template unsigned short hkRelArray<unsigned char>::getOffset() const;
template unsigned short hkRelArray<hknpConvexPolytopeShape::Face>::getOffset() const;
template unsigned short hkRelArray<hkVector4f>::getOffset() const;
template unsigned short hkRelArray<hkcdVertex>::getOffset() const;
template unsigned short hkRelArray<unsigned char>::getSize() const;
template unsigned short hkRelArray<hkVector4f>::getSize() const;
template void hkArrayBase<unsigned char>::removeAtAndCopy(int);
template void hkRefPtr<hknpShapeMassProperties>::setAndDontIncrementRefCount(hknpShapeMassProperties *);
template void hkRefPtr<hkgpConvexHull>::setAndDontIncrementRefCount(hkgpConvexHull *);
template void hkArray<unsigned char, hkContainerHeapAllocator>::setSize(int);
template hknpShapeMassProperties * hkRefPtr<hknpShapeMassProperties>::val() const;
