#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1418df930
// hkaDefaultAnimationControl::~hkaDefaultAnimationControl   hkadefaultanimationcontrol.cpp:72
namespace f4m_1418df940 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    void* ma8; // +0xa8
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142dd1e38[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkaAnimationControl_dtor(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkaDefaultAnimationControl_dtor(Object* apArg1)
{
    void* value = apArg1->mb8;
    apArg1->m0 = DAT_142dd1e38;
    if (value != 0)
    {
        HkRemoveReference(value);
    }
    int value2 = apArg1->mb4;
    apArg1->mb0 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->ma8, (value2 & 0x3fffffff) * 8);
    }
    apArg1->ma8 = 0;
    apArg1->mb4 = 0x80000000;
    hkaAnimationControl_dtor(apArg1);
}
}   // namespace f4m_1418df940

// @f4 0x1418e0040
// hkaDefaultAnimationControl::sampleTracks   hkadefaultanimationcontrol.cpp:357
namespace f4m_1418e0050 {
// src: PC_PDB_2019 (hkaAnimation)
class hkaAnimation : public hkReferencedObject
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;

    int m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
};

// src: PC_PDB_2019 (hkaAnimationBinding)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };

    const char* m_originalSkeletonName;
    hkaAnimation* m_animation;
    hkArray<hkInt16> m_transformTrackToBoneIndices;
    hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
    hkArray<hkInt16> m_partitionIndices;
    hkInt8 m_blendHint;
};

// src: PC_PDB_2019 (hkaSkeleton)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void*> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

// src: PC_PDB_2019 (hkaSkeletonMapper)
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseAIn, hkQsTransformf* poseBInOut, const hkInt16* partitionIndicesA, const hkInt16* partitionIndicesB, hkaAnimationBinding::BlendHint blendHint, const hkReal* weightsA, hkReal* weightsB) const;

    hkaSkeleton* m_skeletonA;
    hkaSkeleton* m_skeletonB;
};

// src: PC_PDB_2019 (hkaDefaultAnimationControlMapperData)
class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaSkeletonMapper* m_mapper;
    hkArray<hkInt16> m_partitionIndicesA;
    hkArray<hkInt16> m_partitionIndicesB;
    hkArray<hkInt16> m_unmappedBones;
};

// src: PC_PDB_2019 (hkaAnimationControl)
class hkaAnimationControl : public hkReferencedObject
{
public:
    hkReal m_localTime;
    hkReal m_weight;
    hkArray<hkUint8> m_transformTrackWeights;
    hkArray<hkUint8> m_floatTrackWeights;
    hkaAnimationBinding* m_binding;
    hkArray<void*> m_listeners;
    hkReal m_motionTrackWeight;
};

// src: PC_PDB_2019 (hkaDefaultAnimationControl)
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;

    hkReal m_masterWeight;
    hkReal m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    hkReal m_easeInvDuration;
    hkReal m_easeT;
    int m_easeStatus;
    hkReal m_cropStartAmountLocalTime;
    hkReal m_cropEndAmountLocalTime;
    hkArray<void*> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// src: PC_PDB_2019 0x1418e0050
void hkaDefaultAnimationControl::sampleTracks(hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const
{
    if (m_mapper == 0)
    {
        m_binding->m_animation->sampleTracks(m_localTime, transformTracksOut, floatTracksOut);
        return;
    }
    const hkaAnimation* animation = m_binding->m_animation;

    const int numTracks = animation->m_numberOfTransformTracks;
    hkQsTransformf* tempTracks = hkAllocateStack<hkQsTransformf>(numTracks);
    m_binding->m_animation->sampleTracks(m_localTime, tempTracks, floatTracksOut);

    const hkaSkeleton* skeleton = m_mapper->m_mapper->m_skeletonB;
    const hkArray<hkQsTransformf, hkContainerHeapAllocator>& refPose = skeleton->m_referencePose;
    const int numUnmapped = m_mapper->m_unmappedBones.getSize();
    for (hkInt16 i = 0; i < numUnmapped; i++)
    {
        transformTracksOut[i] = refPose[m_mapper->m_unmappedBones[i]];
    }

    m_mapper->m_mapper->mapPoseLocalSpace(tempTracks, transformTracksOut, m_mapper->m_partitionIndicesA.begin(), m_mapper->m_partitionIndicesB.begin(),
                                          (hkaAnimationBinding::BlendHint)m_binding->m_blendHint, 0, 0);
    hkDeallocateStack(tempTracks, numTracks);
}
}   // namespace f4m_1418e0050
