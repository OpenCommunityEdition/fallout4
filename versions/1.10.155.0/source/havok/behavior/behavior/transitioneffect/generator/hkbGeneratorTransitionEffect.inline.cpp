// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorTransitionEffect;
class __declspec(dllexport) hkbTransitionEffect;
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

hkEnum<hkbGeneratorTransitionEffect::Stage, signed char> (*phkMath_max2_hkEnum_hkbGeneratorTransitionEffect_Stage_signed_char_hkEnum_hkbGeneratorTransitionEffect_Stage_signed_char)(hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>, hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>) = &hkMath::max2<hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>, hkEnum<hkbGeneratorTransitionEffect::Stage, signed char> >;
template hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>::hkEnum();
template hkEnum<hkbTransitionEffect::EventMode, signed char>::hkEnum();
template hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::hkEnum(hkbTransitionEffect::SelfTransitionMode);
template hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::hkEnum();
template hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::hkEnum(hkbGeneratorTransitionEffect::Stage);
template hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::hkEnum();
template hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::hkEnum(hkbGeneratorTransitionEffect::ToGeneratorState);
template hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::hkEnum();
template hkRefPtr<hkbGenerator>::hkRefPtr();
template void hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>::operator=(hkbGeneratorTransitionEffect::ChildState);
template void hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::operator=(hkbGeneratorTransitionEffect::Stage);
template void hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::operator=(hkbGeneratorTransitionEffect::ToGeneratorState);
template hkBool hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator==(hkbTransitionEffect::SelfTransitionMode) const;
template hkBool hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::operator==(hkbGeneratorTransitionEffect::Stage) const;
template hkBool hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::operator==(hkbGeneratorTransitionEffect::ToGeneratorState) const;
template struct EmitConversion<hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>, hkbTransitionEffect::SelfTransitionMode>;
template struct EmitConversion<hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>, hkbGeneratorTransitionEffect::Stage>;
