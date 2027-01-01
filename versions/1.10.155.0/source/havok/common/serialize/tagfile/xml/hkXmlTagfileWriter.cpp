#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace {

const char *Indenter::get() const {
    return &m_array[0];
}

const hkArray<hkDataClass, hkContainerHeapAllocator> &SeenObjects::getClasses() const {
    return m_classes;
}

const hkArray<hkDataObject_Handle, hkContainerHeapAllocator> &SeenObjects::getObjects() const {
    return m_objects;
}

}  // namespace
