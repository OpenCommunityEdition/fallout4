#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbLayerGenerator::~hkbLayerGenerator() {
    if (getAllocatedSize()) {
        for (int i = 0; i < m_layers.getSize(); ++i) {
            hkbLayer *layer = m_layers[i];
            if (layer) {
                if (layer->m_generator)
                    layer->m_generator->removeReference();
                m_layers[i]->removeReference();
            }
        }
    }
}

void hkbLayerGenerator::collectBindables(hkbBindableCollector &visitor) {
    visitor.collectBindable(this);
    int count = m_layers.getSize();
    for (int i = 0; i < count; ++i) {
        hkbLayer *item = m_layers[i];
        item->collectBindables(visitor);
    }
}

void hkbLayerGenerator::activate(const hkbContext &context) {
    int numLayers = m_layers.getSize();
    m_layerInternalStates.reserveExactly(numLayers);
    m_layerInternalStates.setSize(numLayers);
    hkString::memSet(const_cast<LayerInternalState *>(m_layerInternalStates.begin()), 0, static_cast<unsigned __int64>(numLayers) * 16);
    m_numActiveLayers = 0;
    for (int i = 0; i < numLayers; ++i) {
        m_layerInternalStates[i].m_weight = m_layers[i]->m_onByDefault ? m_layers[i]->m_weight : 0.0f;
        m_layerInternalStates[i].m_onFraction = m_layers[i]->m_onByDefault ? 1.0f : 0.0f;
        m_layerInternalStates[i].m_useMotion = m_layers[i]->m_useMotion;
        if (m_layerInternalStates[i].m_weight > 0.0f || i == m_indexOfSyncMasterChild) {
            ++m_numActiveLayers;
            m_layerInternalStates[i].m_syncNextFrame = true;
            m_layerInternalStates[i].m_isActive = true;
        }
    }
}

int hkbLayerGenerator::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) != 0)
        return m_numActiveLayers;
    return m_layers.getSize();
}

bool hkbLayerGenerator::isValid(const hkbCharacter *character, hkStringPtr &errorString) const {
    if (!m_layers.getSize()) {
        errorString = "A layer generator must have at least one layer.";
        return false;
    }
    bool atLeastOnePositiveWeight = false;
    for (int i = 0; i < m_layers.getSize(); ++i) {
        hkbLayer *layer = m_layers[i];
        if (!layer || !layer->m_generator) {
            errorString = "One of the layer generator is unspecified";
            return false;
        }
        atLeastOnePositiveWeight |= layer->m_weight > 0.0f;
    }
    if (!atLeastOnePositiveWeight)
        errorString = "At least one child needs to have a weight of non zero.";
    return true;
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
