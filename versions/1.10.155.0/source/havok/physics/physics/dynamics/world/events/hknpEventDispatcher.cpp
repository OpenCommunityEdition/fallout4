#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

hknpEventDispatcher::hknpEventDispatcher(hknpWorld *world) {
    m_solverData = 0;
    m_simulationThreadContext = 0;
    m_commandWriter = 0;
    m_world = world;
    m_firstFreeElement = 65535;
    m_entryPool.reserve(256);
    m_bodyToEntryMap.setSize(m_world->getBodyCapacity(), 65535);
}

void hknpEventDispatcher::freeEntry(hknpBodyId id, hknpEventDispatcher::Entry &entry) {
    int entryIndex = &entry - m_entryPool.begin();
    unsigned short prev = 65535;
    unsigned short *head = &m_bodyToEntryMap[id.value()];
    unsigned short cur = *head;
    while (cur != 65535) {
        if (cur == entryIndex)
            break;
        prev = cur;
        cur = m_entryPool[cur].m_nextEntry;
    }
    if (prev == 65535)
        *head = entry.m_nextEntry;
    else
        m_entryPool[prev].m_nextEntry = entry.m_nextEntry;
    entry.m_nextEntry = m_firstFreeElement;
    m_firstFreeElement = entryIndex;
}

hknpEventSignal &hknpEventDispatcher::getSignal(hknpEventType::Enum eventType) {
    for (unsigned short i = *m_bodyToEntryMap.begin(); i != 65535; i = m_entryPool[i].m_nextEntry) {
        if (m_entryPool[i].m_eventType.val() == static_cast<unsigned short>(eventType))
            return m_entryPool[i].m_signal;
    }
    Entry *entry = allocateEntry(hknpBodyId(0));
    entry->m_eventType = eventType;
    return entry->m_signal;
}
