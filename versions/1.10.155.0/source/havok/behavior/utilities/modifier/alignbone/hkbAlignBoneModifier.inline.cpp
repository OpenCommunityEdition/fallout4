// The inline functions and templates of headers that the original's compiler wrote out for hkbAlignBoneModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAlignBoneModifier;

#include "havok/behavior/utilities/modifier/alignbone/hkbalignbonemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkEnum<hkbAlignBoneModifier::AlignModeABAM, signed char>::hkEnum(hkbAlignBoneModifier::AlignModeABAM);
template hkEnum<hkbAlignBoneModifier::AlignModeABAM, signed char>::hkEnum();
template hkEnum<hkbAlignBoneModifier::AlignTargetMode, signed char>::hkEnum(hkbAlignBoneModifier::AlignTargetMode);
template hkEnum<hkbAlignBoneModifier::AlignTargetMode, signed char>::hkEnum();
template struct EmitConversion<hkEnum<hkbAlignBoneModifier::AlignModeABAM, signed char>, hkbAlignBoneModifier::AlignModeABAM>;
template struct EmitConversion<hkEnum<hkbAlignBoneModifier::AlignTargetMode, signed char>, hkbAlignBoneModifier::AlignTargetMode>;
