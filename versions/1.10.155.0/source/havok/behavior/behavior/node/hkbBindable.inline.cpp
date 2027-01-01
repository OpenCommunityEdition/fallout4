// The inline functions and templates of headers that the original's compiler wrote out for hkbBindable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableBindingSet;

#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkRefPtr<hkbVariableBindingSet>::operator=(hkbVariableBindingSet *);
template hkbVariableBindingSet::Binding & hkArrayBase<hkbVariableBindingSet::Binding>::operator[](int);
template int hkArrayBase<hkbVariableBindingSet::Binding>::getSize() const;
