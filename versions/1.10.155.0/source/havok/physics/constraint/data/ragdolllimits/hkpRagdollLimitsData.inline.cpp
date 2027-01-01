// The inline functions and templates of headers that the original's compiler wrote out for hkpRagdollLimitsData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpConeLimitConstraintAtom;
struct __declspec(dllexport) hkpSetLocalRotationsConstraintAtom;
struct __declspec(dllexport) hkpTwistLimitConstraintAtom;
class __declspec(dllexport) hkpRagdollLimitsData;

#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char>::hkEnum();
template void hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char>::operator=(hkpConeLimitConstraintAtom::MeasurementMode);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
