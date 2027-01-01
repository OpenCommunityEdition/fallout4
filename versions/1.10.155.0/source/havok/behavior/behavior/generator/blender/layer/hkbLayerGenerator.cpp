#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkbLayerGenerator::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) != 0)
        return m_numActiveLayers;
    return m_layers.getSize();
}

hkbNode *hkbLayerGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbLayerGenerator(*this);
}

bool hkbLayerGenerator::canRecycleOutput() const {
    return m_numActiveLayers == 1;
}

void hkbLayerGenerator::setLocalTime(const hkbContext &arHkbContext, float afValue) {
    updateSync(arHkbContext);
}

void hkbLayerGenerator::startEcho(float afValue) {
    m_initSync = true;
}
