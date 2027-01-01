// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableBindingSetUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template unsigned int hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::anyIsSet(signed char) const;
template hkbVariableBounds * hkArrayBase<hkbVariableBounds>::begin();
template hkbVariableInfo * hkArrayBase<hkbVariableInfo>::begin();
