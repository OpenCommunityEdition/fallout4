// The inline functions and templates of headers that the original's compiler wrote out for hkbNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbVariableBindingSet>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkBool hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>::operator==(hkbVariableBindingSet::Binding::BindingType) const;
