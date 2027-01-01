#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbBindable::~hkbBindable() {}

void hkbBindable::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
}

void hkbBindable::CacheBindablesCollector::collectBindable(hkbBindable *apHkbBindable) {
    if (apHkbBindable != m_rootBindable && apHkbBindable->m_variableBindingSet)
        m_rootBindable->m_cachedBindables.pushBack(apHkbBindable);
}

void hkbBindable::setVariableBindings(hkbVariableBindingSet *apHkbVariableBindingSet) {
    m_variableBindingSet = apHkbVariableBindingSet;
}
