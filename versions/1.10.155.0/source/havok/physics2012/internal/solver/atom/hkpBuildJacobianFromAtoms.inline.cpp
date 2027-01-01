// The inline functions and templates of headers that the original's compiler wrote out for hkpBuildJacobianFromAtoms.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpMovingSurfaceModifierConstraintAtom;
class __declspec(dllexport) hkpDeformableAngSchema;
class __declspec(dllexport) hkpDeformableLinSchema;
class __declspec(dllexport) hkpStableAngularSchema3d;
class __declspec(dllexport) hkpStableBallSocketSchema;
class __declspec(dllexport) hkpStableStiffSpringSchema;
class __declspec(dllexport) hkpCenterOfMassChangerModifierConstraintAtom;
class __declspec(dllexport) hkpIgnoreModifierConstraintAtom;
class __declspec(dllexport) hkpMassChangerModifierConstraintAtom;
class __declspec(dllexport) hkpSoftContactModifierConstraintAtom;
class __declspec(dllexport) hkpViscousSurfaceModifierConstraintAtom;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverinfo.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath__max2_int)(int, int) = &hkMath::_max2<int>;
template hkBool hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char>::operator!=(hkpConstraintAtom::SolvingMethod) const;
template struct EmitConversion<hkPadSpu<hkpViolatedConstraintArray *>, hkpViolatedConstraintArray *>;
template struct EmitConversion<hkPadSpu<hkpConstraintInstance *>, hkpConstraintInstance *>;
template hkpViolatedConstraintArray * hkPadSpu<hkpViolatedConstraintArray *>::operator->() const;
template hkpVelocityAccumulator const * hkPadSpu<hkpVelocityAccumulator const *>::operator->() const;
