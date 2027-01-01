// The inline functions and templates of headers that the original's compiler wrote out for hkpRagdollConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpConeLimitConstraintAtom;
struct __declspec(dllexport) hkpRagdollMotorConstraintAtom;
struct __declspec(dllexport) hkpTwistLimitConstraintAtom;
class __declspec(dllexport) hkpRagdollConstraintData;
#ifdef BETAVERSION
struct __declspec(dllexport) hkpAngFrictionConstraintAtom;
struct __declspec(dllexport) hkpBallSocketConstraintAtom;
struct __declspec(dllexport) hkpSetupStabilizationAtom;
#endif

#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char>::hkEnum();
template hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::hkEnum(hkpConstraintAtom::SolvingMethod);
template hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::hkEnum();
template void hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char>::operator=(hkpConeLimitConstraintAtom::MeasurementMode);
template void hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::operator=(hkpConstraintAtom::SolvingMethod);
template hkBool hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::operator==(hkpConstraintAtom::SolvingMethod) const;
#endif
