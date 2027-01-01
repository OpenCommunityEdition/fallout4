#include <windows.h>
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

void hkDefaultMemoryTracker::setAssertRemoveAlloc(const hkDefaultMemoryTracker::ClassAlloc *apClassAlloc) {
    EnterCriticalSection(&m_criticalSection.m_section);
    m_assertOnRemove = apClassAlloc;
    LeaveCriticalSection(&m_criticalSection.m_section);
}

void hkDefaultMemoryTracker::onNewReferencedObject(const char *apString, unsigned __int64 aiValue, void *apBuffer) {
    _addClassAlloc(apString, aiValue, apBuffer, 1);
}

void hkDefaultMemoryTracker::onDeleteReferencedObject(void *apBuffer) {
    _removeClassAlloc(apBuffer);
}

void hkDefaultMemoryTracker::onNewObject(const char *apString, unsigned __int64 aiValue, void *apBuffer) {
    _addClassAlloc(apString, aiValue, apBuffer, 0);
}

void hkDefaultMemoryTracker::onDeleteObject(void *apBuffer) {
    _removeClassAlloc(apBuffer);
}

void hkDefaultMemoryTracker::onNewRaw(const char *apString, unsigned __int64 aiValue, void *apBuffer) {
    _addClassAlloc(apString, aiValue, apBuffer, 0);
}

void hkDefaultMemoryTracker::onDeleteRaw(void *apBuffer) {
    _removeClassAlloc(apBuffer);
}
