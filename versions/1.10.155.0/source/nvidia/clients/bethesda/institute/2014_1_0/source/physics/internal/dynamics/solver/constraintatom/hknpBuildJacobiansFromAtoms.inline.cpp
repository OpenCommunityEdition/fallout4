// The inline functions and templates of headers that the original's compiler wrote out for hknpBuildJacobiansFromAtoms.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkp2AngJacobian;
class __declspec(dllexport) hkpVelocityAccumulator;
class __declspec(dllexport) hkp1Lin2AngJacobian;
class __declspec(dllexport) hkp2Lin2AngJacobian;
struct __declspec(dllexport) hkpSetupStabilizationAtom;
struct __declspec(dllexport) hkpDeformableAngConstraintAtom;
struct __declspec(dllexport) hkpDeformableLinConstraintAtom;
class __declspec(dllexport) hkpJacobian1dAngularFrictionSchema;
class __declspec(dllexport) hkpJacobian1dAngularLimitsSchema;
class __declspec(dllexport) hkpJacobian1dAngularMotorSchema;
class __declspec(dllexport) hkpJacobian1dBilateralUserTauSchema;
class __declspec(dllexport) hkpJacobian1dFrictionSchema;
class __declspec(dllexport) hkpJacobian1dPulleySchema;
class __declspec(dllexport) hknpDeformableAngSchema;
class __declspec(dllexport) hknpDeformableLinSchema;
class __declspec(dllexport) hknpStableAngularSchema3d;
class __declspec(dllexport) hknpStableBallSocketSchema;
class __declspec(dllexport) hknpStableStiffSpringSchema;
class __declspec(dllexport) hkpJacobianShiftSolverResultsPointerSchema;
struct __declspec(dllexport) hknpBridgeConstraintAtom;
struct __declspec(dllexport) hkp2dAngConstraintAtom;
struct __declspec(dllexport) hkp3dAngConstraintAtom;
struct __declspec(dllexport) hkpAngLimitConstraintAtom;
struct __declspec(dllexport) hkpAngMotorConstraintAtom;
struct __declspec(dllexport) hkpCogWheelConstraintAtom;
struct __declspec(dllexport) hkpConeLimitConstraintAtom;
struct __declspec(dllexport) hkpLinConstraintAtom;
struct __declspec(dllexport) hkpLinFrictionConstraintAtom;
struct __declspec(dllexport) hkpLinLimitConstraintAtom;
struct __declspec(dllexport) hkpLinMotorConstraintAtom;
struct __declspec(dllexport) hkpLinSoftConstraintAtom;
struct __declspec(dllexport) hkpPulleyConstraintAtom;
struct __declspec(dllexport) hkpRackAndPinionConstraintAtom;
struct __declspec(dllexport) hkpRagdollMotorConstraintAtom;
struct __declspec(dllexport) hkpSetLocalRotationsConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTransformsConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTranslationsConstraintAtom;
struct __declspec(dllexport) hkpStiffSpringConstraintAtom;
struct __declspec(dllexport) hkpTwistLimitConstraintAtom;
class __declspec(dllexport) hkpDeformableAngSchema;
class __declspec(dllexport) hkpDeformableLinSchema;
class __declspec(dllexport) hkpStableAngularSchema3d;
class __declspec(dllexport) hkpStableBallSocketSchema;
class __declspec(dllexport) hkpStableStiffSpringSchema;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/quaternion/hkquaternionutil.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dangularfrictionschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dangularlimitsschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dangularmotorschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dbilateralschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dfrictionschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dpulleyschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianshiftsolverresultspointerschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"
#include "havok/source/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4util.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath__max2_int)(int, int) = &hkMath::_max2<int>;
template hkSimdFloat32 hkp1Lin2AngJacobian::computeDiag<hkpVelocityAccumulator const *>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkpVelocityAccumulator const *const &, hkpVelocityAccumulator const *const &);
template hkpConstraintRuntime * hkAddByteOffset<hkpConstraintRuntime>(hkpConstraintRuntime *, __int64);
template hkpConstraintRuntime * hkAddByteOffsetCpuPtr<hkpConstraintRuntime *>(hkpConstraintRuntime *, __int64);
template void * hkAddByteOffsetCpuPtr<void *>(void *, __int64);
template hkPadSpu<hkVector4f const *>::hkPadSpu();
template hkPadSpu<hkpConstraintQueryStepInfo const *>::hkPadSpu();
template void hkPadSpu<hkVector4f const *>::operator=(hkVector4f const *);
template void hkPadSpu<hkpConstraintQueryStepInfo const *>::operator=(hkpConstraintQueryStepInfo const *);
template struct EmitConversion<hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char>, hkpConeLimitConstraintAtom::MeasurementMode>;
template struct EmitConversion<hkPadSpu<hkVector4f const *>, hkVector4f const *>;
template struct EmitConversion<hkPadSpu<hkpVelocityAccumulator const *>, hkpVelocityAccumulator const *>;
template void hkQuaternionUtilImpl<float>::_computeNlerp(hkQuaternionf const &, hkQuaternionf const &, hkSimdFloat32 const &, hkQuaternionf &);
template void hkSymmetricMatrix3Impl<float>::setMul(hkSimdFloat32 const &, hkSymmetricMatrix3Impl<float> const &);
template float hkPadSpu<float>::val() const;
template hkpSolverResults * hkPadSpu<hkpSolverResults *>::val() const;
template void * hkPadSpu<void *>::val() const;
template hkTransformf const * hkPadSpu<hkTransformf const *>::val() const;
template hkpVelocityAccumulator const * hkPadSpu<hkpVelocityAccumulator const *>::val() const;

template hkSimdFloat32 const hkSimdFloat32::getConstant<50>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<51>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<54>();
template void hkVector4f::normalize<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4f::normalize<4>();
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>() const;
template hkSimdFloat32 const hkVector4UtilImpl<float>::toRange(hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 &);
template hkSimdFloat32 const hkVector4UtilImpl<float>::toRange(hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 &);
