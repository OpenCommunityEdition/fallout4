// The inline functions and templates of headers that the original's compiler wrote out for hkpLimitedHingeConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkp2dAngConstraintAtom;
struct __declspec(dllexport) hkpAngFrictionConstraintAtom;
struct __declspec(dllexport) hkpAngLimitConstraintAtom;
struct __declspec(dllexport) hkpAngMotorConstraintAtom;
struct __declspec(dllexport) hkpBallSocketConstraintAtom;
struct __declspec(dllexport) hkpConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTransformsConstraintAtom;
struct __declspec(dllexport) hkpSetupStabilizationAtom;
class __declspec(dllexport) hkpConstraintData;
class __declspec(dllexport) hkpLimitedHingeConstraintData;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkEnum<hkpConstraintAtom::AtomType, unsigned short>::hkEnum(hkpConstraintAtom::AtomType);
template hkEnum<hkpConstraintAtom::AtomType, unsigned short>::hkEnum();
template hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::hkEnum(hkpConstraintAtom::SolvingMethod);
template hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::hkEnum();
template void hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::operator=(hkpConstraintAtom::SolvingMethod);
template hkBool hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::operator==(hkpConstraintAtom::SolvingMethod) const;
