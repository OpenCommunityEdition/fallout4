// The inline functions and templates of headers that the original's compiler wrote out for hkpMotorBuildJacobian.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpJacobian1dLinearMotorSchema;
class __declspec(dllexport) hkpConstraintMotor;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dlinearmotorschema.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template hkpConstraintQueryStepInfo const * hkPadSpu<hkpConstraintQueryStepInfo const *>::operator->() const;
