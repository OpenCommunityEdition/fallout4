// The inline functions and templates of headers that the original's compiler wrote out for hknpBuildJacobiansFromAtoms.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpVelocityAccumulator;
struct __declspec(dllexport) hkpSetupStabilizationAtom;
struct __declspec(dllexport) hkpDeformableAngConstraintAtom;
struct __declspec(dllexport) hkpDeformableLinConstraintAtom;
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

#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#ifdef BETAVERSION
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

template hkpConstraintRuntime * hkAddByteOffset<hkpConstraintRuntime>(hkpConstraintRuntime *, __int64);
template hkpConstraintRuntime * hkAddByteOffsetCpuPtr<hkpConstraintRuntime *>(hkpConstraintRuntime *, __int64);
template void * hkAddByteOffsetCpuPtr<void *>(void *, __int64);
template hkPadSpu<hkVector4f const *>::hkPadSpu();
template hkPadSpu<hkpConstraintQueryStepInfo const *>::hkPadSpu();
template void hkPadSpu<hkVector4f const *>::operator=(hkVector4f const *);
template void hkPadSpu<hkpConstraintQueryStepInfo const *>::operator=(hkpConstraintQueryStepInfo const *);
template float hkPadSpu<float>::val() const;
template hkpSolverResults * hkPadSpu<hkpSolverResults *>::val() const;
template void * hkPadSpu<void *>::val() const;
template hkTransformf const * hkPadSpu<hkTransformf const *>::val() const;
template hkpVelocityAccumulator const * hkPadSpu<hkpVelocityAccumulator const *>::val() const;

#ifdef BETAVERSION
template hkSimdFloat32 const hkSimdFloat32::getConstant<50>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<51>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<54>();
#endif
