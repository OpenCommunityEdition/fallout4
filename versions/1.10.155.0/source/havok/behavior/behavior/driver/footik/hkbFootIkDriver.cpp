#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbFootIkDriver::~hkbFootIkDriver() {
    for (int i = 0; i < m_internalLegData.getSize(); ++i)
        delete m_internalLegData[i].m_footIkSolver;
}

void hkbFootIkDriver::disableFootIk() {
    reset();
}

const hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> &hkbFootIkDriver::getInternalLegData() const {
    return m_internalLegData;
}
