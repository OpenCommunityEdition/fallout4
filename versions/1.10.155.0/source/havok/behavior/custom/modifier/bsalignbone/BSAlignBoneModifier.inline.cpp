// The inline functions and templates of headers that the original's compiler wrote out for BSAlignBoneModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAlignBoneModifier;
class __declspec(dllexport) BSIAlignBoneModifierSingleton;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsialignbonemodifiersingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkEnum<BSAlignBoneModifier::CONTEXT, signed char>::hkEnum(BSAlignBoneModifier::CONTEXT);
template hkEnum<BSAlignBoneModifier::CONTEXT, signed char>::hkEnum();
template struct EmitConversion<hkEnum<BSAlignBoneModifier::CONTEXT, signed char>, BSAlignBoneModifier::CONTEXT>;
