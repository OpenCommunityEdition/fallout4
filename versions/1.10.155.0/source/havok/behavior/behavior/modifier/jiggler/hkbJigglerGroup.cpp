#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"

hkbJigglerGroup::~hkbJigglerGroup() {}

void hkbJigglerGroup::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_boneIndices)
        m_boneIndices->collectBindables(arHkbBindableCollector);
}
