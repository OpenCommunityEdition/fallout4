#include "havok/animation/animation/animation/util/hkapartitionedanimationutility.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

short hkaPartitionedAnimationUtility::getNumMappedPartitionBones(const short *aToBPartitionMap, const short *partitionIndicesSkeletonA,
    int numPartitionIndicesSkeletonA, const hkaSkeleton *skelB) {
    short numBones = 0;
    for (int i = 0; i < numPartitionIndicesSkeletonA; ++i)
        numBones += skelB->m_partitions[aToBPartitionMap[partitionIndicesSkeletonA[i]]].m_numBones;
    return numBones;
}

void hkaPartitionedAnimationUtility::getPartitionsFromIndices(const hkaSkeleton *skeleton, const hkArray<short,
    hkContainerHeapAllocator> &partitionIndices, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &partitionsOut) {
    for (int i = 0; i < partitionIndices.getSize(); ++i)
        partitionsOut.pushBack(skeleton->m_partitions[partitionIndices[i]]);
}

void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPose(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &arArray,
                                                                const hkArray<short, hkContainerHeapAllocator> &arArray2,
                                                                const hkQsTransformf *apQsTransformf, int aiValue,
                                                                hkQsTransformf *apQsTransformf2) {
    mapPartitionPoseToFullPose(&arArray[0], &arArray2[0], arArray2.getSize(), apQsTransformf, aiValue, apQsTransformf2);
}

void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPoseWithWeights(const hkArray<hkaSkeleton::Partition,
                                                                           hkContainerHeapAllocator> &arArray,
                                                                           const hkArray<short, hkContainerHeapAllocator> &arArray2,
                                                                           const hkQsTransformf *apQsTransformf,
                                                                           const unsigned char *apValue, int aiValue,
                                                                           hkQsTransformf *apQsTransformf2, unsigned char *apValue2) {
    mapPartitionPoseToFullPoseWithWeights(&arArray[0], &arArray2[0], arArray2.getSize(), apQsTransformf, apValue, aiValue, apQsTransformf2,
        apValue2);
}

bool hkaPartitionedAnimationUtility::hasValidPartitions(const hkaAnimationBinding &owner, const hkaSkeleton &limitOwner) {
    __int64 count = owner.m_partitionIndices.getSize();
    int limit = limitOwner.m_partitions.getSize();
    __int64 index = 0;
    if (count <= 0)
        return true;
    const short *item = owner.m_partitionIndices.begin();
    do {
        short iValue = *item;
        if (iValue < 0)
            return false;
        if (iValue >= limit)
            return false;
        ++index;
        ++item;
    } while (index < count);
    return true;
}
