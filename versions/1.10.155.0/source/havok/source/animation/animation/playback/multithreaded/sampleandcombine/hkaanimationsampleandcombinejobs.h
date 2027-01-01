#pragma once
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/playback/multithreaded/hkajobdonenotifier.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

class hkBool;
class hkQsTransformf;
class hkQuaternionf;
class hkaAnimatedSkeleton;
class hkaQuantizedAnimation;

class hkaAnimationSampleAndCombineJobBase : public hkJob {
public:
    enum JobSubType {
        ANIMATION_SAMPLE_AND_COMBINE_JOB_SAMPLE_ONLY,
        ANIMATION_SAMPLE_AND_COMBINE_JOB_SAMPLE_AND_COMBINE,
        ANIMATION_SAMPLE_AND_COMBINE_JOB_QUANTIZED_SAMPLE_AND_COMBINE,
        ANIMATION_SAMPLE_AND_COMBINE_JOB_END,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hkaAnimationSampleAndCombineJobBase(hkaAnimationSampleAndCombineJobBase::JobSubType, unsigned short);
public:
    unsigned int m_bufferSize;  // 0x10
    hkaJobDoneNotifier m_jobDoneNotifier;  // 0x18
};

class hkaAnimationSampleOnlyJob : public hkaAnimationSampleAndCombineJobBase {
public:
    struct AnimationData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AnimationData();
        ~AnimationData();
        void init();
        hkBool isValid() const;
        unsigned int m_frameIndex;  // 0x0
        float m_frameDelta;  // 0x4
        unsigned int m_maxTransformTrack;  // 0x8
        unsigned int m_maxFloatTrack;  // 0xc
        const hkaAnimation * m_animationOnCPU;  // 0x10
        hkaAnimation::AnimationType m_animationType;  // 0x18
        hkaAnimation::DataChunk m_chunks[11];  // 0x20
        int m_numValidChunks;  // 0xd0
        hkQsTransformf * m_poseOut;  // 0xd8
        float * m_floatSlotsOut;  // 0xe0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaAnimationSampleOnlyJob();
    ~hkaAnimationSampleOnlyJob();
    hkBool isValid() const;
    hkaAnimationSampleOnlyJob::AnimationData * m_animData;  // 0x30
    int m_numAnims;  // 0x38
};

class hkaAnimationSampleAndCombineJob : public hkaAnimationSampleAndCombineJobBase {
public:
    struct ControlData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ControlData();
        ~ControlData();
        void init();
        hkBool isValid() const;
        unsigned int m_frameIndex;  // 0x0
        float m_frameDelta;  // 0x4
        float m_weight;  // 0x8
        hkaAnimationBinding m_binding;  // 0x10
        hkaAnimation::AnimationType m_animationType;  // 0x68
        hkaAnimation::DataChunk m_chunks[11];  // 0x70
        int m_numValidChunks;  // 0x120
        const unsigned char * m_transformTrackWeights;  // 0x128
        int m_numTransformTrackWeights;  // 0x130
        const unsigned char * m_floatTrackWeights;  // 0x138
        int m_numFloatTrackWeights;  // 0x140
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaAnimationSampleAndCombineJob();
    ~hkaAnimationSampleAndCombineJob();
    hkBool isValid() const;
    const hkaAnimatedSkeleton * m_animatedSkeletonOnCPU;  // 0x30
    hkQsTransformf * m_referencePose;  // 0x38
    float m_referencePoseWeightThreshold;  // 0x40
    unsigned int m_numSkeletonBones;  // 0x44
    const short * m_parentIndices;  // 0x48
    unsigned int m_maxBone;  // 0x50
    unsigned int m_maxFloatSlot;  // 0x54
    hkaAnimationSampleAndCombineJob::ControlData * m_animationControls;  // 0x58
    unsigned int m_numAnimationControls;  // 0x60
    unsigned short m_maxTransformTracksInAllAnimations;  // 0x64
    unsigned short m_maxFloatTracksInAllAnimations;  // 0x66
    hkQsTransformf * m_poseOut;  // 0x68
    float * m_floatSlotsOut;  // 0x70
    const hkaSkeleton::Partition * m_partitions;  // 0x78
    short m_numPartitions;  // 0x80
};

class hkaQuantizedSampleAndCombineJob : public hkaAnimationSampleAndCombineJobBase {
public:
    enum PerJobBlendFlags {
        SLERP = 1,
        NORMALIZE,
    };
    struct QuantizedAnimationEntry {
        enum BlendFlags {
            ADDITIVE = 1,
            SUBTRACTIVE,
            MIRRORED = 4,
            PARTITIONS = 8,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setAnimData(const hkaQuantizedAnimation *);
        const unsigned char * m_animData;  // 0x0
        unsigned int m_numAnimData;  // 0x8
        float m_sampleTime;  // 0xc
        float m_weight;  // 0x10
        float * m_perBoneWeights;  // 0x18
        float * m_perFloatWeights;  // 0x20
        const short * m_partitionIndices;  // 0x28
        short m_numPartitionIndices;  // 0x30
        unsigned int m_flags;  // 0x34
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaQuantizedSampleAndCombineJob();
    ~hkaQuantizedSampleAndCombineJob();
    unsigned int m_numAnimations;  // 0x30
    hkaQuantizedSampleAndCombineJob::QuantizedAnimationEntry * m_animations;  // 0x38
    unsigned int m_numBones;  // 0x40
    unsigned int m_numFloats;  // 0x44
    const hkQsTransformf * m_referenceBones;  // 0x48
    const float * m_referenceFloats;  // 0x50
    const short * m_parentIndices;  // 0x58
    float m_minimumWeight;  // 0x60
    float m_frameSteppingTolerance;  // 0x64
    unsigned int m_flags;  // 0x68
    const short * m_mirroredBonePairMap;  // 0x70
    const hkQuaternionf * m_mirroredBoneInvariants;  // 0x78
    const hkaSkeleton::Partition * m_partitions;  // 0x80
    short m_numPartitions;  // 0x88
    hkQsTransformf * m_bonesOut;  // 0x90
    float * m_floatsOut;  // 0x98
    float * m_boneWeightsOut;  // 0xa0
    float * m_floatWeightsOut;  // 0xa8
};
