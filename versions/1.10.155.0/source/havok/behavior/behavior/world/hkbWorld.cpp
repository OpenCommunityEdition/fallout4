#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkArray<hkbCharacter *, hkContainerHeapAllocator> &hkbWorld::getCharacters() const {
    return m_characters;
}

void hkbWorld::link(hkbCharacter *apHkbCharacter) {
    link(apHkbCharacter, apHkbCharacter->getBehavior());
}
