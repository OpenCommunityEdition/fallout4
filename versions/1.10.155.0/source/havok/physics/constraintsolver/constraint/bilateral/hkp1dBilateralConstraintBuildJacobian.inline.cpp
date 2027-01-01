// The inline functions and templates of headers that the original's compiler wrote out for hkp1dBilateralConstraintBuildJacobian.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpJacobian1dBilateralSchema;
class __declspec(dllexport) hkpJacobian1dLinearLimitsSchema;
class __declspec(dllexport) hkpJacobian1dAngularSchema;
class __declspec(dllexport) hkpJacobianSetCenterOfMassSchema;
class __declspec(dllexport) hkpJacobianAddVelocitySchema;
class __declspec(dllexport) hkpJacobianSetMassSchema;
class __declspec(dllexport) hkpJacobianSchema;
class __declspec(dllexport) hkp1Lin2AngJacobian;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dangularschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dbilateralschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dlinearlimitsschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobiancallbackschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hkpSolverResults * hkPadSpu<hkpSolverResults *>::operator->() const;
