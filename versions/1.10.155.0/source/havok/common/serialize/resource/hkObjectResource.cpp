#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"
#include "havok/source/common/serialize/resource/hkresource.h"

void hkObjectResource::setClassNameRegistry(const hkClassNameRegistry *apClassNameRegistry) {
    m_classRegistry = apClassNameRegistry;
}

void hkObjectResource::setTypeInfoRegistry(const hkTypeInfoRegistry *apTypeInfoRegistry) {
    m_typeRegistry = apTypeInfoRegistry;
}

const char *hkObjectResource::getName() const {
    return 0;
}

void hkObjectResource::getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &arArray,
                                         hkArray<hkResource::Export, hkContainerHeapAllocator> &arArray2) const {}

const char *hkObjectResource::getContentsTypeName() const {
    return m_topLevelObject.m_class->getName();
}
