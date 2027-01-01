// The inline functions and templates of headers that the original's compiler wrote out for hknpLinearSurfaceVelocity.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSurfaceVelocity;
class __declspec(dllexport) hknpLinearSurfaceVelocity;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkEnum<hknpLinearSurfaceVelocity::ProjectMethod, unsigned char>::hkEnum();
template hkEnum<hknpSurfaceVelocity::Space, unsigned char>::hkEnum();
template void hkEnum<hknpLinearSurfaceVelocity::ProjectMethod, unsigned char>::operator=(hknpLinearSurfaceVelocity::ProjectMethod);
template hkBool hkEnum<hknpSurfaceVelocity::Space, unsigned char>::operator==(hknpSurfaceVelocity::Space) const;
template struct EmitConversion<hkEnum<hknpLinearSurfaceVelocity::ProjectMethod, unsigned char>, hknpLinearSurfaceVelocity::ProjectMethod>;
