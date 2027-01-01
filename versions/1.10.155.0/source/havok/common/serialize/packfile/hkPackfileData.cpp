#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"
#include "havok/source/common/serialize/resource/hkresource.h"

class Dummy;

void hkPackfileData::callDestructors() {
    if (m_destructorsEnabled && m_trackedTypes.getSize() > 0) {
        for (Dummy *it = m_trackedObjects.getIterator(); m_trackedObjects.isValid(it); it = m_trackedObjects.getNext(it)) {
            const hkTypeInfo *typeInfo = m_trackedTypes.getWithDefault(m_trackedObjects.getValue(it), 0);
            if (typeInfo)
                const_cast<hkTypeInfo *>(typeInfo)->cleanupLoadedObject(m_trackedObjects.getKey(it));
        }
    }
    m_topLevelObject = 0;
    m_trackedObjects.clear();
    m_trackedTypes.clear();
}

void hkPackfileData::getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &impOut, hkArray<hkResource::Export,
    hkContainerHeapAllocator> &expOut) const {
    impOut = m_imports;
    expOut = m_exports;
}

unsigned int hkPackfileData::finishedObjects() const {
    return m_trackedTypes.getSize() != 0 ? 1 : 0;
}

void hkPackfileData::setContentsWithName(void *apBuffer, const char *apString) {
    m_topLevelObject = apBuffer;
}

void hkPackfileData::setPackfileClassNameRegistry(const hkClassNameRegistry *apClassNameRegistry) {
    m_packfileClassRegistry = apClassNameRegistry;
}
