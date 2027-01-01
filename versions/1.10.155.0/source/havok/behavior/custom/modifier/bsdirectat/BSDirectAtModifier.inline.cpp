// The inline functions and templates of headers that the original's compiler wrote out for BSDirectAtModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSDirectAtModifier;
class __declspec(dllexport) BSIDirectAtModifierSingleton;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsidirectatmodifiersingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkEnum<BSDirectAtModifier::CONTEXT, signed char>::hkEnum(BSDirectAtModifier::CONTEXT);
template hkEnum<BSDirectAtModifier::CONTEXT, signed char>::hkEnum();
template hkEnum<BSDirectAtModifier::TARGET, signed char>::hkEnum(BSDirectAtModifier::TARGET);
template hkEnum<BSDirectAtModifier::TARGET, signed char>::hkEnum();
template struct EmitConversion<hkEnum<BSDirectAtModifier::CONTEXT, signed char>, BSDirectAtModifier::CONTEXT>;
template struct EmitConversion<hkEnum<BSDirectAtModifier::TARGET, signed char>, BSDirectAtModifier::TARGET>;
