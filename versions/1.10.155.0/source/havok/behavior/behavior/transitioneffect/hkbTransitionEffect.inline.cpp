// The inline functions and templates of headers that the original's compiler wrote out for hkbTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableBindingSet;
class __declspec(dllexport) hkbGenerator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase();
template hkBool hkEnum<hkbTransitionEffect::EventMode, signed char>::operator==(hkbTransitionEffect::EventMode) const;
template struct EmitConversion<hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>, hkbVariableBindingSet::Binding::BindingType>;
template struct EmitConversion<hkEnum<hkbTransitionEffect::EventMode, signed char>, hkbTransitionEffect::EventMode>;
