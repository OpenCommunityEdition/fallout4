// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableBindingSetUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkrefvariant.h"
#endif

template signed char hkbVariableValue::get<signed char>() const;
template short hkbVariableValue::get<short>() const;
template void hkbVariableValue::set<signed char>(signed char);
template void hkbVariableValue::set<short>(short);
template unsigned int hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::anyIsSet(signed char) const;
template hkbVariableBounds * hkArrayBase<hkbVariableBounds>::begin();
template hkbVariableInfo * hkArrayBase<hkbVariableInfo>::begin();

#ifdef BETAVERSION
template hkRefVariant const & hkArrayBase<hkRefVariant>::operator[](int) const;
#endif
