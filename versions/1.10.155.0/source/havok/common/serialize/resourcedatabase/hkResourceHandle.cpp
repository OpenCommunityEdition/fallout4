#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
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

hkMemoryResourceHandle::~hkMemoryResourceHandle() {}

void hkMemoryResourceHandle::clearExternalLinks() {
    m_references.clear();
}

void hkMemoryResourceHandle::setName(const char *apString) {
    m_name = apString;
}

void *hkMemoryResourceHandle::getObject() const {
    return m_variant.val();
}

const hkClass *hkMemoryResourceHandle::getClass() const {
    return m_variant.getClass();
}

void hkMemoryResourceHandle::setObject(void *apBuffer, const hkClass *apClass) {
    m_variant.set(apBuffer, apClass);
}

hkMemoryResourceContainer::hkMemoryResourceContainer(const char *apString) : m_name(apString), m_parent(0) {}

hkMemoryResourceContainer::~hkMemoryResourceContainer() {}

hkResourceHandle *hkMemoryResourceContainer::createResource(const char *name, void *obj, const hkClass *klass) {
    hkMemoryResourceHandle *h = new hkMemoryResourceHandle;
    h->setName(name);
    h->setObject(obj, klass);
    m_resourceHandles.pushBack(hkRefPtr<hkMemoryResourceHandle>(h));
    h->removeReference();
    return h;
}

int hkMemoryResourceContainer::getNumContainers() {
    return m_children.getSize();
}

hkResourceContainer *hkMemoryResourceContainer::findContainerByName(const char *containerName,
    const hkResourceContainer *prevContainer) const {
    int i = 0;
    while (prevContainer && i < m_children.getSize() && m_children[i++].val() != prevContainer)
        ;
    for (; i < m_children.getSize(); ++i) {
        hkMemoryResourceContainer *container = m_children[i].val();
        if (!containerName || !hkString::strCmp(containerName, container->m_name.cString()))
            return container;
    }
    return 0;
}
