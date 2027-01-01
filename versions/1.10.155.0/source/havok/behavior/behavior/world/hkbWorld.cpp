#include <xmmintrin.h>
#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"

const hkVector4f &hkbWorld::getUp() const {
    return m_up;
}

void hkbWorld::setUp(const hkVector4f &arVector4f) {
    m_up = arVector4f;
}

void hkbWorld::addCharacter(hkbCharacter *character, bool activateCharacter) {
    if (character) {
        character->addReference();
        m_characters.pushBack(character);
        character->setWorld(this);
        if (activateCharacter)
            character->activate();
        for (int i = 0; i < m_listeners.getSize(); ++i)
            m_listeners[i]->characterAddedCallback(character);
    }
}

void hkbWorld::removeCharacter(hkbCharacter *character, bool deactivate, bool deactivateBehavior) {
    int characterIndex = m_characters.indexOf(character);
    if (m_attachmentManager)
        m_attachmentManager->detachCharacter(character);
    m_characters.removeAt(characterIndex);
    if (deactivate)
        character->deactivate(deactivateBehavior);
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->characterRemovedCallback(character);
    character->setWorld(0);
    character->removeReference();
}

const hkArray<hkbCharacter *, hkContainerHeapAllocator> &hkbWorld::getCharacters() const {
    return m_characters;
}

void hkbWorld::activateAllCharacters() const {
    int count = m_characters.getSize();
    for (int i = 0; i < count; ++i)
        m_characters[i]->activate();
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

int hkbWorld::getEventId(const char *apArg2) const {
    return m_eventLinker.m_nameToIdMap.getWithDefault(apArg2, -1);
}

int hkbWorld::getVariableId(const char *name) const {
    return m_variableLinker.m_nameToIdMap.getWithDefault(name, 0xffffffffffffffff);
}

void hkbWorld::updateAllCharacters(float afValue) {
    for (int i = 0; i < m_workingData->m_numCharacters; ++i)
        updateCharacter(afValue, m_workingData->m_contexts[i], *m_workingData->m_contexts[i].m_character, this);
}

void hkbWorld::transferSharedEvents() {
    if (m_sharedEventQueue->getSize() > 0) {
        hkLocalPointerMap<const hkbCharacter *, hkbEventQueue *,
            hkContainerHeapAllocator> characterToEventQueue(m_workingData->m_numCharacters);
        hkLocalPointerMap<const hkbCharacter *, int, hkContainerHeapAllocator> characterToId(m_workingData->m_numCharacters);
        for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
            hkbCharacter *character = m_workingData->m_contexts[i].m_character;
            characterToEventQueue.insert(character, character->getEventQueue());
            reinterpret_cast<hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator> *>(&characterToId)->insert(character, i);
        }
        m_sharedEventQueue->sortDeterministically(characterToId);
        m_sharedEventQueue->transferEvents(characterToEventQueue);
    }
}
