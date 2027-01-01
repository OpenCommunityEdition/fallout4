// The inline functions and templates of headers that the original's compiler wrote out for hclLandscapeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setWMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkAlgorithm::swap<hkAabb16>(hkAabb16 &, hkAabb16 &);
template hkFixedArray<unsigned short>::hkFixedArray();
template hkLocalBuffer<unsigned short>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned short *>::hkPadSpu();
template hkLocalBuffer<unsigned short>::~hkLocalBuffer();
template void hkPadSpu<unsigned short *>::operator=(unsigned short *);
template unsigned short & hkFixedArray<unsigned short>::operator[](int);
template struct EmitConversion<hkEnum<hclShapeType, int>, hclShapeType>;
template struct EmitConversion<hkPadSpu<unsigned short *>, unsigned short *>;
template hclStandardLinkConstraintSetMx::Single const * hkArrayBase<hclStandardLinkConstraintSetMx::Single>::begin() const;
template unsigned short * hkFixedArray<unsigned short>::begin();
template int hkArrayBase<hclStandardLinkConstraintSetMx::Single>::getSize() const;
template void hkMxVectorf<4>::setW(hkMxVectorf<4> const &);
template void hkMxSinglef<4>::setZero();
template unsigned short * hkPadSpu<unsigned short *>::val() const;
