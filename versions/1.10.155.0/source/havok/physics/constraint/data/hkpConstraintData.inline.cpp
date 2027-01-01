// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkp2dAngConstraintAtom;
struct __declspec(dllexport) hkp3dAngConstraintAtom;
struct __declspec(dllexport) hkpAngConstraintAtom;
struct __declspec(dllexport) hkpAngLimitConstraintAtom;
struct __declspec(dllexport) hkpAngMotorConstraintAtom;
struct __declspec(dllexport) hkpBallSocketConstraintAtom;
struct __declspec(dllexport) hkpCogWheelConstraintAtom;
struct __declspec(dllexport) hkpConeLimitConstraintAtom;
struct __declspec(dllexport) hkpDeformableAngConstraintAtom;
struct __declspec(dllexport) hkpDeformableLinConstraintAtom;
struct __declspec(dllexport) hkpLinConstraintAtom;
struct __declspec(dllexport) hkpLinFrictionConstraintAtom;
struct __declspec(dllexport) hkpLinLimitConstraintAtom;
struct __declspec(dllexport) hkpLinMotorConstraintAtom;
struct __declspec(dllexport) hkpLinSoftConstraintAtom;
struct __declspec(dllexport) hkpPulleyConstraintAtom;
struct __declspec(dllexport) hkpRackAndPinionConstraintAtom;
struct __declspec(dllexport) hkpRagdollMotorConstraintAtom;
struct __declspec(dllexport) hkpStiffSpringConstraintAtom;
struct __declspec(dllexport) hkpTwistLimitConstraintAtom;
struct __declspec(dllexport) hkpWheelFrictionConstraintAtom;
struct __declspec(dllexport) hkpAngFrictionConstraintAtom;
struct __declspec(dllexport) hkpSetLocalRotationsConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTransformsConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTranslationsConstraintAtom;
struct __declspec(dllexport) hkpSetupStabilizationAtom;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath__max2_int)(int, int) = &hkMath::_max2<int>;
template hkpConstraintAtom const * hkAddByteOffsetConst<hkpConstraintAtom const>(hkpConstraintAtom const *, __int64);
