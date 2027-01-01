// The inline functions and templates of headers that the original's compiler wrote out for hknpScaledConvexShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpScaledConvexShape;
class __declspec(dllexport) hknpScaledConvexShapeBase;
class __declspec(dllexport) hknpShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template unsigned int hkVector4f::allComponentsEqual<3>() const;
template unsigned int hkVector4f::allExactlyEqual<3>(hkVector4f const &) const;
template hkFixedArray<hkcdVertex>::hkFixedArray();
template hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<hkcdVertex>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkcdVertex *>::hkPadSpu();
template hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalBuffer<hkcdVertex>::~hkLocalBuffer();
template void hkPadSpu<hkcdVertex *>::operator=(hkcdVertex *);
template hkcdVertex & hkFixedArray<hkcdVertex>::operator[](int);
template struct EmitConversion<hkPadSpu<hkcdVertex *>, hkcdVertex *>;
template hkcdVertex * hkFixedArray<hkcdVertex>::begin();
template void hkVector4UtilImpl<float>::translatePlane(hkVector4f const &, hkVector4f &);
template hkcdVertex * hkPadSpu<hkcdVertex *>::val() const;
