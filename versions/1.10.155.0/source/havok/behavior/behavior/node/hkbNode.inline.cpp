// The inline functions and templates of headers that the original's compiler wrote out for hkbNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableBindingSet;

#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkEnum<hkbNode::CloneState, signed char>::hkEnum(hkbNode::CloneState);
template hkEnum<hkbNode::CloneState, signed char>::hkEnum();
template hkEnum<hkbNodeType, unsigned char>::hkEnum(hkbNodeType);
template hkEnum<hkbNodeType, unsigned char>::hkEnum();
template hkRefPtr<hkbVariableBindingSet>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkBool hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>::operator==(hkbVariableBindingSet::Binding::BindingType) const;
template hkBool hkEnum<hkbNodeType, unsigned char>::operator!=(hkbNodeType) const;
