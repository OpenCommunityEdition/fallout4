// The inline functions and templates of headers that the original's compiler wrote out for hkbBlendingTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBlendingTransitionEffect;

#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>::hkEnum(hkbBlendCurveUtils::BlendCurve);
template hkEnum<hkbBlendingTransitionEffect::EndMode, signed char>::hkEnum(hkbBlendingTransitionEffect::EndMode);
template hkEnum<hkbBlendingTransitionEffect::EndMode, signed char>::hkEnum();
template hkFlags<hkbBlendingTransitionEffect::FlagBits, unsigned short>::hkFlags(unsigned short);
template hkFlags<hkbBlendingTransitionEffect::FlagBits, unsigned short>::hkFlags();
template struct EmitConversion<hkEnum<hkbBlendingTransitionEffect::EndMode, signed char>, hkbBlendingTransitionEffect::EndMode>;
