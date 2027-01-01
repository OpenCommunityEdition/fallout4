#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.local.h"

void hkDummyMemoryTrackerImpl::onNewReferencedObject(const char *apString, unsigned __int64 aiValue, void *apBuffer) {}

void hkDummyMemoryTrackerImpl::onDeleteReferencedObject(void *apBuffer) {}

void hkDummyMemoryTrackerImpl::onNewObject(const char *apString, unsigned __int64 aiValue, void *apBuffer) {}

void hkDummyMemoryTrackerImpl::onDeleteObject(void *apBuffer) {}

void hkDummyMemoryTrackerImpl::onNewRaw(const char *apString, unsigned __int64 aiValue, void *apBuffer) {}

void hkDummyMemoryTrackerImpl::onDeleteRaw(void *apBuffer) {}

void hkDummyMemoryTrackerImpl::addTypeDefinition(const hkMemoryTracker::TypeDefinition &arTypeDefinition) {}

const hkMemoryTracker::TypeDefinition *hkDummyMemoryTrackerImpl::findTypeDefinition(const char *apString) {
    return 0;
}

unsigned __int64 hkDummyMemoryTrackerImpl::getTypeDefinitions(const hkMemoryTracker::TypeDefinition **apTypeDefinition) {
    return 0;
}

void hkDummyMemoryTrackerImpl::clearTypeDefinitions() {}

void hkMemoryTracker::setInstance(hkMemoryTracker *apMemoryTracker) {
    s_singleton = apMemoryTracker;
}

const hkMemoryTracker::ClassDefinition *hkMemoryTracker::findClassDefinition(const hkSubString &arSubString) {
    const hkMemoryTracker::TypeDefinition *pFindTypeDefinition = findTypeDefinition(arSubString);
    if (pFindTypeDefinition && pFindTypeDefinition->m_type == 1)
        return static_cast<const hkMemoryTracker::ClassDefinition *>(pFindTypeDefinition);
    return 0;
}

const hkMemoryTracker::ClassDefinition *hkMemoryTracker::findClassDefinition(const char *apString) {
    const hkMemoryTracker::TypeDefinition *pFindTypeDefinition = findTypeDefinition(apString);
    if (pFindTypeDefinition && pFindTypeDefinition->m_type == 1)
        return static_cast<const hkMemoryTracker::ClassDefinition *>(pFindTypeDefinition);
    return 0;
}
