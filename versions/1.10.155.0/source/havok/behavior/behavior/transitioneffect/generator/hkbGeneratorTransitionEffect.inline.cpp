// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorTransitionEffect;
class __declspec(dllexport) hkbTransitionEffect;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>::hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>();
template hkEnum<hkbTransitionEffect::EventMode, signed char>::hkEnum<hkbTransitionEffect::EventMode, signed char>();
template hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::hkEnum(hkbTransitionEffect::SelfTransitionMode);
template hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>();
template hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::hkEnum(hkbGeneratorTransitionEffect::Stage);
template hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>();
template hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::hkEnum(hkbGeneratorTransitionEffect::ToGeneratorState);
template hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>();
template hkRefPtr<hkbGenerator>::hkRefPtr<hkbGenerator>();
template void hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char>::operator=(hkbGeneratorTransitionEffect::ChildState);
template void hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::operator=(hkbGeneratorTransitionEffect::Stage);
template void hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::operator=(hkbGeneratorTransitionEffect::ToGeneratorState);
template hkBool hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator==(hkbTransitionEffect::SelfTransitionMode) const;
template hkBool hkEnum<hkbGeneratorTransitionEffect::Stage, signed char>::operator==(hkbGeneratorTransitionEffect::Stage) const;
template hkBool hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char>::operator==(hkbGeneratorTransitionEffect::ToGeneratorState) const;
