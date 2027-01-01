#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkabone.h"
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

void hkaPose::init(hkaPose::PoseSpace space, const hkaSkeleton *, const hkArrayBase<hkQsTransformf> &pose) {
    int numBones = m_skeleton->m_bones.getSize();
    m_modelPose._setSize(hkContainerHeapAllocator::s_alloc, numBones);
    m_localPose._setSize(hkContainerHeapAllocator::s_alloc, numBones);
    m_boneFlags._setSize(hkContainerHeapAllocator::s_alloc, numBones);
    if (space == LOCAL_SPACE)
        setPoseLocalSpace(pose);
    else
        setPoseModelSpace(pose);
    int numFloats = m_skeleton->m_floatSlots.getSize();
    int rounded = numFloats + 3 & -4;
    m_floatSlotValues._reserveExactly(hkContainerHeapAllocator::s_alloc, rounded);
    m_floatSlotValues._setSize(hkContainerHeapAllocator::s_alloc, m_skeleton->m_floatSlots.getSize(), 0.0f);
}

const hkQsTransformf &hkaPose::calculateBoneModelSpace(int theBoneIdx) const {
    int rootIdx = theBoneIdx;
    while (m_boneFlags[rootIdx] & 2) {
        short parentIdx = m_skeleton->m_parentIndices[rootIdx];
        if (parentIdx == -1) {
            m_modelPose[rootIdx] = m_localPose[rootIdx];
            m_boneFlags[rootIdx] &= ~0x2;
            break;
        }
        m_boneFlags[rootIdx] |= 8;
        rootIdx = parentIdx;
    }
    for (int bone = rootIdx + 1; bone <= theBoneIdx; ++bone) {
        if (m_boneFlags[bone] & 8) {
            short iValue = m_skeleton->m_parentIndices[bone];
            m_modelPose[bone].setMul(m_modelPose[iValue], m_localPose[bone]);
            m_boneFlags[bone] &= ~0xA;
        }
    }
    return m_modelPose[theBoneIdx];
}

const hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::getSyncedPoseLocalSpace() const {
    syncLocalSpace();
    return m_localPose;
}

const hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::getSyncedPoseModelSpace() const {
    syncModelSpace();
    return m_modelPose;
}

hkQsTransformf &hkaPose::accessBoneLocalSpace(int boneIdx) {
    makeAllChildrenLocalSpace(boneIdx);
    getBoneLocalSpace(boneIdx);
    m_boneFlags[boneIdx] = 2;
    m_modelInSync = false;
    return m_localPose[boneIdx];
}

hkQsTransformf &hkaPose::accessBoneModelSpace(int boneIdx, hkaPose::PropagateOrNot propagateOrNot) {
    if (!propagateOrNot)
        makeFirstChildrenModelSpace(boneIdx);
    else
        makeAllChildrenLocalSpace(boneIdx);
    getBoneModelSpace(boneIdx);
    m_boneFlags[boneIdx] = 1;
    m_localInSync = false;
    return m_modelPose[boneIdx];
}

hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::accessSyncedPoseLocalSpace() {
    syncLocalSpace();
    return accessUnsyncedPoseLocalSpace();
}

hkArray<hkQsTransformf, hkContainerHeapAllocator> &hkaPose::accessSyncedPoseModelSpace() {
    syncModelSpace();
    return accessUnsyncedPoseModelSpace();
}

void hkaPose::enforceSkeletonConstraintsLocalSpace() {
    int numBones = m_skeleton->m_bones.getSize();
    syncLocalSpace();
    for (int boneIdx = 0; boneIdx < numBones; ++boneIdx) {
        if (m_skeleton->m_bones[boneIdx].m_lockTranslation) {
            m_localPose[boneIdx].m_translation = m_skeleton->m_referencePose[boneIdx].m_translation;
            setFlag(boneIdx, 2);
            setFlag(boneIdx, 4);
        } else {
            short parentIdx = m_skeleton->m_parentIndices[boneIdx];
            if (parentIdx != -1 && isFlagOn(parentIdx, 4)) {
                setFlag(boneIdx, 2);
                setFlag(boneIdx, 4);
            }
        }
    }
    clearInternalFlags();
}

hkBool hkaPose::checkInternalFlagIsClear(unsigned int auiValue) const {
    return hkBool(true);
}
