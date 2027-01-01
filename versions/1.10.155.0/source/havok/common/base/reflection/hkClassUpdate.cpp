#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

void hkClass::updateMetadataInplace(hkClass **c, int sourceVersion) {
    hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> updated;
    for (int i = 0; c[i]; ++i)
        updateMetadataInplace(c[i], updated, sourceVersion);
}
