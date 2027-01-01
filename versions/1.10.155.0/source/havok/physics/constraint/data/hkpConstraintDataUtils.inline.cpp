// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintDataUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpBallAndSocketConstraintData;
class __declspec(dllexport) hkpDeformableFixedConstraintData;
class __declspec(dllexport) hkpFixedConstraintData;
class __declspec(dllexport) hkpHingeConstraintData;
class __declspec(dllexport) hkpHingeLimitsData;
class __declspec(dllexport) hkpLimitedHingeConstraintData;
class __declspec(dllexport) hkpPointToPathConstraintData;
class __declspec(dllexport) hkpPointToPlaneConstraintData;
class __declspec(dllexport) hkpPrismaticConstraintData;
class __declspec(dllexport) hkpPulleyConstraintData;
class __declspec(dllexport) hkpRagdollConstraintData;
class __declspec(dllexport) hkpRagdollLimitsData;
class __declspec(dllexport) hkpStiffSpringConstraintData;
class __declspec(dllexport) hkpWheelConstraintData;
struct __declspec(dllexport) hkpBridgeAtoms;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"
#include "havok/physics/constraint/data/fixed/hkpfixedconstraintdata.h"
#include "havok/physics/constraint/data/hinge/hkphingeconstraintdata.h"
#include "havok/physics/constraint/data/hingelimits/hkphingelimitsdata.h"
#include "havok/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#include "havok/physics/constraint/data/pointtoplane/hkppointtoplaneconstraintdata.h"
#include "havok/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"
#include "havok/physics/constraint/data/pulley/hkppulleyconstraintdata.h"
#include "havok/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"
#include "havok/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"
#include "havok/physics/constraint/data/wheel/hkpwheelconstraintdata.h"
#include "havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"
#include "havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h"
#include "havok/source/physics/constraint/data/hingelimits/hkphingelimitsdata.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#include "havok/source/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"
#include "havok/source/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"
#include "havok/source/physics/constraint/data/wheel/hkpwheelconstraintdata.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template struct Emit<void (*)(const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::aCos>;
template struct Emit<const hkpConstraintAtom * (hkpBallAndSocketConstraintData::Atoms::*)() const, &hkpBallAndSocketConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpDeformableFixedConstraintData::Atoms::*)() const, &hkpDeformableFixedConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpFixedConstraintData::Atoms::*)() const, &hkpFixedConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpHingeConstraintData::Atoms::*)() const, &hkpHingeConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpHingeLimitsData::Atoms::*)() const, &hkpHingeLimitsData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpLimitedHingeConstraintData::Atoms::*)() const, &hkpLimitedHingeConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpPointToPlaneConstraintData::Atoms::*)() const, &hkpPointToPlaneConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpPrismaticConstraintData::Atoms::*)() const, &hkpPrismaticConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpPulleyConstraintData::Atoms::*)() const, &hkpPulleyConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpRagdollConstraintData::Atoms::*)() const, &hkpRagdollConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpRagdollLimitsData::Atoms::*)() const, &hkpRagdollLimitsData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpStiffSpringConstraintData::Atoms::*)() const, &hkpStiffSpringConstraintData::Atoms::getAtoms>;
template struct Emit<const hkpConstraintAtom * (hkpWheelConstraintData::Atoms::*)() const, &hkpWheelConstraintData::Atoms::getAtoms>;
template struct Emit<int (hkpBallAndSocketConstraintData::Atoms::*)() const, &hkpBallAndSocketConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpDeformableFixedConstraintData::Atoms::*)() const, &hkpDeformableFixedConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpFixedConstraintData::Atoms::*)() const, &hkpFixedConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpHingeConstraintData::Atoms::*)() const, &hkpHingeConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpHingeLimitsData::Atoms::*)() const, &hkpHingeLimitsData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpLimitedHingeConstraintData::Atoms::*)() const, &hkpLimitedHingeConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpPointToPlaneConstraintData::Atoms::*)() const, &hkpPointToPlaneConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpPrismaticConstraintData::Atoms::*)() const, &hkpPrismaticConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpPulleyConstraintData::Atoms::*)() const, &hkpPulleyConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpRagdollConstraintData::Atoms::*)() const, &hkpRagdollConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpRagdollLimitsData::Atoms::*)() const, &hkpRagdollLimitsData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpStiffSpringConstraintData::Atoms::*)() const, &hkpStiffSpringConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<int (hkpWheelConstraintData::Atoms::*)() const, &hkpWheelConstraintData::Atoms::getSizeOfAllAtoms>;
