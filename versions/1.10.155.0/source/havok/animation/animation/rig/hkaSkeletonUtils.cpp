#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/animation/rig/hkaskeletonutils.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkaSkeletonUtils::getAncestors(const hkaSkeleton &arHkaSkeleton, short asValue, hkArray<short, hkContainerHeapAllocator> &arArray) {
    for (short i = arHkaSkeleton.m_parentIndices[asValue]; i != -1; i = arHkaSkeleton.m_parentIndices[i])
        arArray.pushBack(i);
}
