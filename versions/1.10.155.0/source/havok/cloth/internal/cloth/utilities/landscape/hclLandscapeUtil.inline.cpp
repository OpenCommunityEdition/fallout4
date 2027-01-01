// The inline functions and templates of headers that the original's compiler wrote out for hclLandscapeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setWMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setWMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template hkFixedArray<unsigned short>::hkFixedArray();
template hkLocalBuffer<unsigned short>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned short *>::hkPadSpu();
template hkLocalBuffer<unsigned short>::~hkLocalBuffer();
template void hkPadSpu<unsigned short *>::operator=(unsigned short *);
template unsigned short & hkFixedArray<unsigned short>::operator[](int);
template hkPadSpu<unsigned short *>::operator unsigned short *() const;
template hclStandardLinkConstraintSetMx::Single const * hkArrayBase<hclStandardLinkConstraintSetMx::Single>::begin() const;
template unsigned short * hkFixedArray<unsigned short>::begin();
template int hkArrayBase<hclStandardLinkConstraintSetMx::Single>::getSize() const;
template void hkMxVectorf<4>::setW(hkMxVectorf<4> const &);
template void hkMxSinglef<4>::setZero();
template unsigned short * hkPadSpu<unsigned short *>::val() const;
