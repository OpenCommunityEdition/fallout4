#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"

extern hkClass hkResourceBaseClass;
extern hkClass hkResourceHandleClass;
extern hkClass hkResourceContainerClass;
extern hkClass hkMemoryResourceHandleClass;
extern hkClass hkMemoryResourceHandleExternalLinkClass;
extern hkClass hkMemoryResourceContainerClass;

const hkClass &hkMemoryResourceContainer::staticClass() {
    return hkMemoryResourceContainerClass;
}

const hkClass &hkMemoryResourceHandle::ExternalLink::staticClass() {
    return hkMemoryResourceHandleExternalLinkClass;
}

const hkClass &hkMemoryResourceHandle::staticClass() {
    return hkMemoryResourceHandleClass;
}

const hkClass &hkResourceBase::staticClass() {
    return hkResourceBaseClass;
}

const hkClass &hkResourceContainer::staticClass() {
    return hkResourceContainerClass;
}

const hkClass &hkResourceHandle::staticClass() {
    return hkResourceHandleClass;
}
