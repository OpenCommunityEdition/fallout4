#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/animation/rig/hkaskeletonutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

void hkaSkeletonUtils::transformLocalBoneToModelBone(int boneIndex, const short *parentIndices, const hkQsTransformf *poseLocal,
    hkQsTransformf &boneModelOut) {
    boneModelOut = poseLocal[boneIndex];
    int parent = parentIndices[boneIndex];
    while (parent >= 0) {
        boneModelOut.setMul(poseLocal[parent], boneModelOut);
        parent = parentIndices[parent];
    }
}

void hkaSkeletonUtils::getAncestors(const hkaSkeleton &arHkaSkeleton, short asValue, hkArray<short, hkContainerHeapAllocator> &arArray) {
    for (short i = arHkaSkeleton.m_parentIndices[asValue]; i != -1; i = arHkaSkeleton.m_parentIndices[i])
        arArray.pushBack(i);
}

void hkaSkeletonUtils::calcAabb(unsigned int numBones, const hkQsTransformf *poseLocal, const short *parentIndices,
    const hkQsTransformf &worldFromModel, hkAabb &aabbOut) {
    aabbOut.setEmpty();
    hkArray<hkQsTransformf, hkContainerHeapAllocator> poseWorld;
    poseWorld.setSize(numBones);
    transformLocalPoseToWorldPose(numBones, parentIndices, worldFromModel, poseLocal, const_cast<hkQsTransformf *>(poseWorld.begin()));
    for (unsigned int i = 0; i < numBones; ++i)
        aabbOut.includePoint(poseWorld[i].m_translation);
}
