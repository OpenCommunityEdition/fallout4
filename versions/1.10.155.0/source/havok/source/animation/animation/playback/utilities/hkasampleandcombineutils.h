#pragma once
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hkBool;
class hkQsTransformf;

class hkaSampleAndCombineUtils {
public:
    struct TransformBlendParameters {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        TransformBlendParameters();
        const hkQsTransformf * m_animationTransformsIn;  // 0x0
        int m_maxTransformTrackIndex;  // 0x8
        int m_numBones;  // 0xc
        int m_numPartitionIndices;  // 0x10
        float m_masterWeight;  // 0x14
        const unsigned char * m_perBoneWeights;  // 0x18
        const short * m_trackToBoneMapping;  // 0x20
        const short * m_partitionIndices;  // 0x28
        const hkaSkeleton::Partition * m_skeletonPartitions;  // 0x30
    };
    struct FloatBlendParameters {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        FloatBlendParameters();
        const float * m_floatTracksIn;  // 0x0
        int m_maxFloatTrackIndex;  // 0x8
        int m_numFloatSlots;  // 0xc
        float m_masterWeight;  // 0x10
        const unsigned char * m_perFloatTrackWeights;  // 0x18
        const short * m_floatTrackToFloatSlotMapping;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void blendNormal(hkaSampleAndCombineUtils::TransformBlendParameters &, hkQsTransformf *, float *);
    static void blendAdditive(hkaSampleAndCombineUtils::TransformBlendParameters &, hkQsTransformf *, hkaAnimationBinding::BlendHint);
    static void blendNormalFloat(hkaSampleAndCombineUtils::FloatBlendParameters &, float *, float *);
    static int getMaxTrackIndex(const short *, const unsigned char *, unsigned int, unsigned int, hkBool);
    static void scaleTranslations(float, hkQsTransformf *, int);
    static void copyReferencePose(hkQsTransformf *, float *, const hkQsTransformf *, unsigned int, const float *, unsigned int);
    static void copyReferencePose(hkQsTransformf *, float *, const hkaSkeleton *);
};
