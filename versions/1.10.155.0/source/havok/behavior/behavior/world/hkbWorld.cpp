#include <xmmintrin.h>
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkVector4f &hkbWorld::getUp() const {
    return m_up;
}

void hkbWorld::setUp(const hkVector4f &arVector4f) {
    m_up = arVector4f;
}

const hkArray<hkbCharacter *, hkContainerHeapAllocator> &hkbWorld::getCharacters() const {
    return m_characters;
}

void hkbWorld::addListener(hkbWorldListener *apHkbWorldListener) {
    m_listeners.pushBack(apHkbWorldListener);
}

const hkArray<hkbWorldListener *, hkContainerHeapAllocator> &hkbWorld::getListeners() const {
    return m_listeners;
}

void hkbWorld::link(hkbCharacter *apHkbCharacter) {
    link(apHkbCharacter, apHkbCharacter->getBehavior());
}

void hkbWorld::unlink(hkbCharacter *apHkbCharacter) {
    hkbBehaviorGraph *pBehavior = apHkbCharacter->getBehavior();
    if (pBehavior && pBehavior->isLinked()) {
        hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors(*apHkbCharacter);
        hkbBehaviorLinkingUtils::removeAnnotationTriggers(*pBehavior);
    }
}

void hkbWorld::updateAllCharacters(float afValue) {
    for (int i = 0; i < m_workingData->m_numCharacters; ++i)
        updateCharacter(afValue, m_workingData->m_contexts[i], *m_workingData->m_contexts[i].m_character, this);
}
