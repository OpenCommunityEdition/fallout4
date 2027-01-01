#include <windows.h>
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class Dummy;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkDefaultMemoryTrackerClass;

const hkClass hkDefaultMemoryTrackerClass("hkDefaultMemoryTracker", &hkReferencedObjectClass, sizeof(hkDefaultMemoryTracker), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

void hkDefaultMemoryTracker::clearTrackingHistory() {
    m_deletedMap.clear();
    m_createdMap.clear();
}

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

void hkDefaultMemoryTracker::addTypeDefinition(const hkMemoryTracker::TypeDefinition &def) {
    hkCriticalSectionLock lock(&m_criticalSection);
    if (!findTypeDefinition(def.m_typeName))
        m_nameTypeMap.insert(def.m_typeName, &def);
}

void hkDefaultMemoryTracker::clearTypeDefinitions() {
    EnterCriticalSection(&m_criticalSection.m_section);
    m_nameTypeMap.reset();
    LeaveCriticalSection(&m_criticalSection.m_section);
}

unsigned __int64 hkDefaultMemoryTracker::getTypeDefinitions(const hkMemoryTracker::TypeDefinition **typeDefinitions) {
    if (typeDefinitions) {
        Dummy *iter = m_nameTypeMap.getIterator();
        for (; m_nameTypeMap.isValid(iter); iter = m_nameTypeMap.getNext(iter))
            *typeDefinitions++ = m_nameTypeMap.getValue(iter);
    }
    return m_nameTypeMap.getSize();
}
