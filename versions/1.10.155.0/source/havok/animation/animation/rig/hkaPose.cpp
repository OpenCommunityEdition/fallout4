#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaPose::hkaPose(hkaPose::PoseSpace aePoseSpace, const hkaSkeleton *apHkaSkeleton, const hkArrayBase<hkQsTransformf> &arArrayBase) :
                 m_skeleton(apHkaSkeleton) {
    init(aePoseSpace, apHkaSkeleton, arArrayBase);
}

hkaPose::hkaPose(hkaPose::PoseSpace aePoseSpace, const hkaSkeleton *apHkaSkeleton, const hkQsTransformf *apQsTransformf, int aiValue) :
                 m_skeleton(apHkaSkeleton) {
    init(aePoseSpace, apHkaSkeleton, hkArrayBase<hkQsTransformf>(const_cast<hkQsTransformf *>(apQsTransformf), aiValue,
        aiValue | 0x80000000));
}

const hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::getSyncedPoseLocalSpace() const {
    syncLocalSpace();
    return m_localPose;
}

const hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::getSyncedPoseModelSpace() const {
    syncModelSpace();
    return m_modelPose;
}

hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::accessSyncedPoseLocalSpace() {
    syncLocalSpace();
    return accessUnsyncedPoseLocalSpace();
}

hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::accessSyncedPoseModelSpace() {
    syncModelSpace();
    return accessUnsyncedPoseModelSpace();
}

hkBool hkaPose::checkInternalFlagIsClear(unsigned int auiValue) const {
    return hkBool(true);
}
