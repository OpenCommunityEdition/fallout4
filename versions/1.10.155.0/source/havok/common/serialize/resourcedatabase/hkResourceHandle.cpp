#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkMemoryResourceHandle::hkMemoryResourceHandle() {}

hkMemoryResourceHandle::hkMemoryResourceHandle(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                               hkResourceHandle(aFinishLoadedObjectFlag), m_variant(aFinishLoadedObjectFlag),
                                               m_name(aFinishLoadedObjectFlag), m_references(aFinishLoadedObjectFlag) {}

void hkMemoryResourceHandle::setName(const char *apString) {
    m_name = apString;
}

const hkClass *hkMemoryResourceHandle::getClass() const {
    return m_variant.getClass();
}

void hkMemoryResourceHandle::setObject(void *apBuffer, const hkClass *apClass) {
    m_variant.set(apBuffer, apClass);
}

hkMemoryResourceContainer::hkMemoryResourceContainer(const char *apString) : m_name(apString), m_parent(0) {}

int hkMemoryResourceContainer::getNumContainers() {
    return m_children.getSize();
}
