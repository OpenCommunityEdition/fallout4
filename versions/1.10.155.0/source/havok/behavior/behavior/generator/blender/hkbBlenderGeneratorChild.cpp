#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"

hkbBlenderGeneratorChild::~hkbBlenderGeneratorChild() {}

void hkbBlenderGeneratorChild::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_boneWeights)
        m_boneWeights->collectBindables(arHkbBindableCollector);
}
