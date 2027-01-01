#include "havok/behavior/behavior/generator/script/hkbscriptgenerator.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbScriptGenerator::hkbScriptGenerator() : hkbGenerator(HKB_NODE_TYPE_SCRIPT_GENERATOR), m_refOnActivate(-1), m_refOnPreUpdate(-1),
                                       m_refOnGenerate(-1), m_refOnHandleEvent(-1), m_refOnDeactivate(-1), m_timeStep(0.0f) {}

bool hkbScriptGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_child) {
        arStringPtr = "You must specify a child generator.";
        return false;
    }
    return true;
}

hkbNode *hkbScriptGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbScriptGenerator(*this);
}

bool hkbScriptGenerator::canRecycleOutput() const {
    return true;
}
