// The inline functions and templates of headers that the original's compiler wrote out for hkpSolverExport.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpStableBallSocketSchema;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraint/export/hkpsolverexport.inl"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.h"
#include "havok/physics/constraintsolver/solve/fpu/hkpfpusolverexport.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template hkSimdFloat32 const hkSolverExport::integrateAngularRhs<hkpVelocityAccumulator>(hkpVelocityAccumulator const &, hkpVelocityAccumulator const &, hkp2AngJacobian const *, hkSimdFloat32 const &, hkSimdFloat32 const &);
template hkSimdFloat32 const hkSolverExport::integrateRhs<hkpVelocityAccumulator>(hkpVelocityAccumulator const &, hkpVelocityAccumulator const &, hkp1Lin2AngJacobian const *, hkSimdFloat32 const &, hkSimdFloat32 const &);
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<1>>;
