// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactJacobianUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8f.inl"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.inl"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorfutil.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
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
template void hkMxVectorUtil::gatherUnpackFirst<4, 32>(hkHalf const *, hkMxVectorf<4> &);
template void hkMxVectorUtil::gatherUnpackSecond<4, 32>(hkHalf const *, hkMxVectorf<4> &);
template hkHalf const * hkAddByteOffsetConst<hkHalf>(hkHalf const *, __int64);
template hkQuaternionf const * hkAddByteOffsetConst<hkQuaternionf>(hkQuaternionf const *, __int64);
template void hkMxVectorf<2>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf_Implementation::mulSHR<2>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::mulSHR<3>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::mulSHR<4>(hkVector4f *, hkSimdFloat32 const *);
template struct Emit<void (*)(const hkQuaternionf *, const hkVector4f *, hkVector4f *), &hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<1>>;
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<2>(hkQuaternionf const *, hkVector4f const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<3>(hkQuaternionf const *, hkVector4f const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<4>(hkQuaternionf const *, hkVector4f const *, hkVector4f *);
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
template void hkMxQuaternionf_Implementation::gatherQH<1, 0>::apply(hkVector4f *, hkQuaternionf const *);
template void hkMxQuaternionf_Implementation::gatherQH<2, 0>::apply(hkVector4f *, hkQuaternionf const *);
template void hkMxQuaternionf_Implementation::gatherQH<3, 0>::apply(hkVector4f *, hkQuaternionf const *);
template void hkMxQuaternionf_Implementation::gatherQH<4, 0>::apply(hkVector4f *, hkQuaternionf const *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackFirstH<1, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackFirstH<2, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackFirstH<3, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackFirstH<4, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackSecondH<1, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackSecondH<2, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackSecondH<3, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gatherUnpackSecondH<4, 32>::apply(hkHalf const *, hkVector4f *);
template void hkMxVectorf_Implementation::hAddH<2, 3>::apply(hkMxVectorf<2> const &, hkVector4f &);
template void hkMxHalf8f_Implementation::scatterH8H<2, 32>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<3, 32>::apply(hkVector4f const *, hkHalf *);
template void hkMxHalf8f_Implementation::scatterH8H<4, 32>::apply(hkVector4f const *, hkHalf *);
template void hkMxVectorf<4>::mul(hkMxRealf<4> const &);
template void hkMxVectorf<4>::setAdd(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template void hkMxRealf<4>::setBroadcast(hkVector4f const &);
template void hkMxVectorf<2>::setZero();
template void hkMxVectorf<4>::store(float *) const;
template struct Emit<void (hkMxVectorf<2>::*)(hkMatrix4f &) const, &hkMxVectorf<2>::storeTransposed4>;
