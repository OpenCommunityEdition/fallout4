#pragma once
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hkQsTransformf;
class hkStringPtr;
class hkaAnimationBinding;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkaPartitionedAnimationUtility {
public:
    struct Input {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_numberOfTransformTracks;  // 0x0
        int m_numberOfPoses;  // 0x4
        const hkQsTransformf * m_animationData;  // 0x8
        const hkaSkeleton * m_skeleton;  // 0x10
        int m_numberOfPartitions;  // 0x18
        hkStringPtr * m_partitionNames;  // 0x20
    };
    struct Output {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkQsTransformf * m_transformsOut;  // 0x0
        short * m_partitionIndicesOut;  // 0x8
        int m_numTotalTranformsOut;  // 0x10
        int m_numTransformTracksOut;  // 0x14
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
