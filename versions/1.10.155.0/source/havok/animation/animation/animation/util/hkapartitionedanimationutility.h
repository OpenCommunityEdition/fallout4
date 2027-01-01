#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hkQsTransformf;
class hkStringPtr;
class hkaAnimationBinding;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkaPartitionedAnimationUtility {
public:
    struct Input {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Input);
        int m_numberOfTransformTracks;  // 0x0
        int m_numberOfPoses;  // 0x4
        const hkQsTransformf * m_animationData;  // 0x8
        const hkaSkeleton * m_skeleton;  // 0x10
        int m_numberOfPartitions;  // 0x18
        hkStringPtr * m_partitionNames;  // 0x20
    };
    struct Output {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        hkQsTransformf * m_transformsOut;  // 0x0
        short * m_partitionIndicesOut;  // 0x8
        int m_numTotalTranformsOut;  // 0x10
        int m_numTransformTracksOut;  // 0x14
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaPartitionedAnimationUtility);
    static void createPartitionedAnimation(const hkaPartitionedAnimationUtility::Input &, hkaPartitionedAnimationUtility::Output &);
    static void getPartitionIndices(hkStringPtr *, int, const hkaSkeleton *, short *);
    static void setPartitionPoseToReference(const hkaSkeleton *, const short *, int, hkQsTransformf *);
    static short getNumberOfBonesInPartitions(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &);
    static short getNumMappedPartitionBones(const short *, const short *, int, const hkaSkeleton *);
    static void getMappedPartitionIndices(const short *, const short *, int, const hkaSkeleton *, short *);
    static void getPartitionsFromIndices(const hkaSkeleton *, const hkArray<short, hkContainerHeapAllocator> &, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &);
    static void mapPartitionPoseToFullPose(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &, const hkQsTransformf *, int, hkQsTransformf *);
    static void mapPartitionPoseToFullPose(const hkaSkeleton::Partition *, const short *, int, const hkQsTransformf *, int, hkQsTransformf *);
    static void mapPartitionPoseToFullPose(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &, const hkArray<short, hkContainerHeapAllocator> &, const hkQsTransformf *, int, hkQsTransformf *);
    static void mapPartitionPoseToFullPoseWithWeights(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &, const hkQsTransformf *, const unsigned char *, int, hkQsTransformf *, unsigned char *);
    static void mapPartitionPoseToFullPoseWithWeights(const hkaSkeleton::Partition *, const short *, int, const hkQsTransformf *, const float *, int, hkQsTransformf *, float *);
    static void mapPartitionPoseToFullPoseWithWeights(const hkaSkeleton::Partition *, const short *, int, const hkQsTransformf *, const unsigned char *, int, hkQsTransformf *, unsigned char *);
    static void mapPartitionPoseToFullPoseWithWeights(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> &, const hkArray<short, hkContainerHeapAllocator> &, const hkQsTransformf *, const unsigned char *, int, hkQsTransformf *, unsigned char *);
    static bool hasValidPartitions(const hkaAnimationBinding &, const hkaSkeleton &);
private:
    static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *, hkStringPtr *);
};
