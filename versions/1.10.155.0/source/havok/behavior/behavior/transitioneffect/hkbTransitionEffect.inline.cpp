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

template hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase();
template hkBool hkEnum<hkbTransitionEffect::EventMode, signed char>::operator==(hkbTransitionEffect::EventMode) const;
