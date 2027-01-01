#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/hktrackerclassdefinition.h"

hkTrackerTypeInit::hkTrackerTypeInit(const hkMemoryTracker::TypeDefinition &arTypeDefinition) : m_definition(arTypeDefinition),
                                     m_next(s_initLinkedList) {
    s_initLinkedList = this;
}

void hkTrackerTypeInit::registerTypes(hkMemoryTracker *apMemoryTracker) {
    for (hkTrackerTypeInit *pS_initLinkedList = s_initLinkedList; pS_initLinkedList; pS_initLinkedList = pS_initLinkedList->m_next)
        apMemoryTracker->addTypeDefinition(pS_initLinkedList->m_definition);
}
