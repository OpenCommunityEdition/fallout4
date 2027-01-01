#include "havok/behavior/utilities/generator/pinbones/hkbpinbonesgenerator.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

hkbPinBonesGenerator::hkbPinBonesGenerator() : hkbGenerator(HKB_NODE_TYPE_PIN_BONE_GENERATOR), m_fraction(1.0f) {}

hkbPinBonesGenerator::~hkbPinBonesGenerator() {
}

void hkbPinBonesGenerator::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_boneIndices)
        m_boneIndices->collectBindables(arHkbBindableCollector);
}

bool hkbPinBonesGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_referenceFrameGenerator) {
        arStringPtr = "You must specify a reference frame generator.";
        return false;
    }
    if (!m_pinnedGenerator) {
        arStringPtr = "You must specify a pinnedGenerator.";
        return false;
    }
    return true;
}

hkbNode *hkbPinBonesGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbPinBonesGenerator(*this);
}
