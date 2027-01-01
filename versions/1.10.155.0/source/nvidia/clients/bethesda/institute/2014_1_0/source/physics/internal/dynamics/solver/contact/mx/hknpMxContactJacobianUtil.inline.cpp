// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactJacobianUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkHalf8Util_unpackFirstInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackFirstInterleaved;
void (*phkHalf8Util_unpackSecondInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackSecondInterleaved;
template void hkMxVectorf_Implementation::addMulH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxQuaternionf<4>::gather<0>(hkQuaternionf const *);
template hkHalf const * hkAddByteOffsetConst<hkHalf>(hkHalf const *, __int64);
template hkQuaternionf const * hkAddByteOffsetConst<hkQuaternionf>(hkQuaternionf const *, __int64);
template void hkMxVectorf<2>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf_Implementation::mulSHR<2>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::mulSHR<3>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::mulSHR<4>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxHalf8<4>::scatter<32>(hkHalf *) const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setAddSH<1>>;
template void hkMxVectorf_Implementation::setAddSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxRealf_Implementation::setBCHR<2>(hkSimdFloat32 *, hkVector4f const &);
template void hkMxRealf_Implementation::setBCHR<3>(hkSimdFloat32 *, hkVector4f const &);
template void hkMxRealf_Implementation::setBCHR<4>(hkSimdFloat32 *, hkVector4f const &);
template struct Emit<void (*)(const hkVector4f *, float *), &hkMxVectorf_Implementation::storeRH<1>>;
template void hkMxVectorf_Implementation::storeRH<2>(hkVector4f const *, float *);
template void hkMxVectorf_Implementation::storeRH<3>(hkVector4f const *, float *);
template void hkMxVectorf_Implementation::storeRH<4>(hkVector4f const *, float *);
template void hkMxVectorf<2>::addMul(hkMxVectorf<2> const &, hkMxVectorf<2> const &);
template void hkMxVectorf<4>::mul(hkMxRealf<4> const &);
template void hkMxVectorf<4>::setAdd(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template void hkMxRealf<4>::setBroadcast(hkVector4f const &);
template void hkMxVectorf<2>::setZero();
template void hkMxVectorf<4>::store(float *) const;
template struct Emit<void (hkMxVectorf<2>::*)(hkMatrix4f &) const, &hkMxVectorf<2>::storeTransposed4>;
