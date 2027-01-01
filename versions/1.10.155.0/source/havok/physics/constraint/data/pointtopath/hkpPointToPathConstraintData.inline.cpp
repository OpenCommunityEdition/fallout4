// The inline functions and templates of headers that the original's compiler wrote out for hkpPointToPathConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkp1dAngularBilateralConstraintInfo;
class __declspec(dllexport) hkp1dLinearBilateralConstraintInfo;
class __declspec(dllexport) hkpPointToPathConstraintData;
struct __declspec(dllexport) hkpConstraintInfo;

#include <xmmintrin.h>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#include "havok/physics/constraintsolver/constraint/bilateral/hkp1dbilateralconstraintinfo.h"
#include "havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>::hkEnum(hkpPointToPathConstraintData::OrientationConstraintType);
template hkPadSpu<hkpSolverResults *>::hkPadSpu();
template void hkPadSpu<hkpSolverResults *>::operator=(hkpSolverResults *);
template hkBool hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>::operator==(hkpPointToPathConstraintData::OrientationConstraintType) const;
template hkBool hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>::operator!=(hkpPointToPathConstraintData::OrientationConstraintType) const;
