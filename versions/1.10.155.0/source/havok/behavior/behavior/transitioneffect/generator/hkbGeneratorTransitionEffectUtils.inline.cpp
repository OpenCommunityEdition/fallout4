// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorTransitionEffectUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>, hkbGeneratorTransitionEffect::ChildState>;
