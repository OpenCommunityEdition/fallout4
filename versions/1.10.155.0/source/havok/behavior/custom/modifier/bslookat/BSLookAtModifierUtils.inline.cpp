// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include <xmmintrin.h>
#include "havok/behavior/custom/modifier/bslookat/bslookatmodifierutils.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template hkBool hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char>::operator==(BSLookAtModifier::CHARACTER_TYPE) const;
template hkBool hkEnum<BSLookAtModifier::TARGET, signed char>::operator!=(BSLookAtModifier::TARGET) const;
template struct EmitConversion<hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char>, BSLookAtModifier::CHARACTER_TYPE>;
template struct Emit<void (BSLookAtModifierUtils::LimitAngles::*)(), &BSLookAtModifierUtils::LimitAngles::Reset>;
template struct Emit<void (BSLookAtModifierUtils::TargetAngles::*)(), &BSLookAtModifierUtils::TargetAngles::Reset>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSLookAtModifierUtils::LimitAngles(); }
void EmitCall2(void *p) { ::new (p) BSLookAtModifierUtils::TargetAngles(); }
#pragma inline_depth()
