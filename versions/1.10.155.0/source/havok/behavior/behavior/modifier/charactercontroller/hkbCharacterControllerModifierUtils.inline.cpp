// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterControllerModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkBool hkEnum<hkbCharacterControllerModifier::MotionMode, signed char>::operator==(hkbCharacterControllerModifier::MotionMode) const;
template struct EmitConversion<hkEnum<hkbCharacterControllerModifier::InitialVelocityCoordinates, signed char>, hkbCharacterControllerModifier::InitialVelocityCoordinates>;
template struct EmitConversion<hkEnum<hkbCharacterControllerModifier::MotionMode, signed char>, hkbCharacterControllerModifier::MotionMode>;
