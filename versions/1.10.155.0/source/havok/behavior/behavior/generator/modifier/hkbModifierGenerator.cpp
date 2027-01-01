#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbModifierGenerator::hkbModifierGenerator() : hkbGenerator(HKB_NODE_TYPE_MODIFIER_GENERATOR) {
    m_userData |= FLAG_ACTIVE_ONLY;
}

hkbModifierGenerator::~hkbModifierGenerator() {}

bool hkbModifierGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_generator) {
        arStringPtr = "You must specify a child generator.";
        return false;
    }
    if (!m_modifier) {
        arStringPtr = "You must specify a child modifier.";
        return false;
    }
    return true;
}

hkbNode *hkbModifierGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbModifierGenerator(*this);
}

bool hkbModifierGenerator::canRecycleOutput() const {
    return true;
}

void hkbModifierGenerator::setModifier(hkbModifier *apHkbModifier) {
    m_modifier = apHkbModifier;
}

void hkbModifierGenerator::setGenerator(hkbGenerator *apHkbGenerator) {
    m_generator = apHkbGenerator;
}
