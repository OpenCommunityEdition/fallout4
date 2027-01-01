#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

extern hkClass hkbVariableBindingSetClass;
extern hkClass hkbVariableBindingSetBindingClass;

const hkClass &hkbVariableBindingSet::Binding::staticClass() {
    return hkbVariableBindingSetBindingClass;
}

const hkClass &hkbVariableBindingSet::staticClass() {
    return hkbVariableBindingSetClass;
}
