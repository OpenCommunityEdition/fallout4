#include "havok/behavior/behavior/generator/script/hkbscriptgenerator.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"

bool hkbScriptGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_child) {
        arStringPtr = "You must specify a child generator.";
        return false;
    }
    return true;
}

bool hkbScriptGenerator::canRecycleOutput() const {
    return true;
}
