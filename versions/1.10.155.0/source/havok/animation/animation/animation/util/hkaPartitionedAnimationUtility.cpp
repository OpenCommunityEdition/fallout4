#include "havok/animation/animation/animation/util/hkapartitionedanimationutility.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
