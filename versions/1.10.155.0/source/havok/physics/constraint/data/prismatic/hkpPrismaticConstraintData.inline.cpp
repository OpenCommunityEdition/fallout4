// The inline functions and templates of headers that the original's compiler wrote out for hkpPrismaticConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpAngConstraintAtom;
struct __declspec(dllexport) hkpLinConstraintAtom;
struct __declspec(dllexport) hkpLinFrictionConstraintAtom;
struct __declspec(dllexport) hkpLinLimitConstraintAtom;
struct __declspec(dllexport) hkpLinMotorConstraintAtom;
class __declspec(dllexport) hkpPrismaticConstraintData;
#ifdef BETAVERSION
struct __declspec(dllexport) hkpConstraintAtom;
struct __declspec(dllexport) hkpSetLocalTransformsConstraintAtom;
class __declspec(dllexport) hkpConstraintData;
#endif

#include <xmmintrin.h>
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#endif

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;

#ifdef BETAVERSION
template hkEnum<hkpConstraintAtom::AtomType, unsigned short>::hkEnum(hkpConstraintAtom::AtomType);
template hkEnum<hkpConstraintAtom::AtomType, unsigned short>::hkEnum();
#endif
