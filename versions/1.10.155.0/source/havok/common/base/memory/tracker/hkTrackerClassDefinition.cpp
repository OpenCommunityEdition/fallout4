#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/hktrackerclassdefinition.h"

hkTrackerTypeInit::hkTrackerTypeInit(const hkMemoryTracker::TypeDefinition &arTypeDefinition) : m_definition(arTypeDefinition), m_next(s_initLinkedList) {
    s_initLinkedList = this;
}
