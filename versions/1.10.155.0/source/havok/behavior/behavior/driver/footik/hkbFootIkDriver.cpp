#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbFootIkDriver::disableFootIk() {
    reset();
}

const hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> &hkbFootIkDriver::getInternalLegData() const {
    return m_internalLegData;
}
