// The inline functions and templates of headers that the original's compiler wrote out for hkp1dBilateralConstraintBuildJacobian.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpJacobian1dAngularSchema;
class __declspec(dllexport) hkp1Lin2AngJacobian;

#include "havok/physics/constraintsolver/jacobian/hkpjacobian1dangularschema.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkpSolverResults * hkPadSpu<hkpSolverResults *>::operator->() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
