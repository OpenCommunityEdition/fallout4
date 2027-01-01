#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/hknativepackfileutils.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/resource/hkresource.h"

namespace hkNativePackfileUtils { void unload(void *, int); }
namespace hkNativePackfileUtils { void getImportsExports(const void *, hkArray<hkResource::Export, hkContainerHeapAllocator> &, hkArray<hkResource::Import, hkContainerHeapAllocator> &); }

namespace LOCALNAMESPACE {

hkNativeResource::hkNativeResource(hkArray<char, hkContainerHeapAllocator> &arArray, void *apBuffer, const char *apString) :
                                   m_contents(apBuffer), m_contentsTypeName(apString) {
    m_data.swap(arArray);
}

void hkNativeResource::callDestructors() {
    if (m_contents) {
        hkNativePackfileUtils::unload(&m_data[0], m_data.getSize());
        m_contents = 0;
        m_contentsTypeName = 0;
    }
}

const char *hkNativeResource::getName() const {
    return "hkNativeResource";
}

void hkNativeResource::getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &arArray,
                                         hkArray<hkResource::Export, hkContainerHeapAllocator> &arArray2) const {
    hkNativePackfileUtils::getImportsExports(&m_data[0], arArray2, arArray);
}

const char *hkNativeResource::getContentsTypeName() const {
    return m_contentsTypeName;
}

}  // namespace LOCALNAMESPACE
