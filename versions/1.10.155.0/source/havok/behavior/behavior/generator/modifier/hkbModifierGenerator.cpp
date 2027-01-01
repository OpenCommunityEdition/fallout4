#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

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

bool hkbModifierGenerator::canRecycleOutput() const {
    return true;
}
