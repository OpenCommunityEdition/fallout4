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

// @f4 0x1418dfed0
// hkaDefaultAnimationControl::getSkeletonMapper   hkadefaultanimationcontrol.cpp:293
namespace f4m_1418dfee0 {
struct Node_1418dfee0 {
    char pad00[0xb8];
    Node_1418dfee0* unkB8;
};

struct Inner_1418dfee0 {
    char pad00[0x10];
    void* unk10;
};

void* hkaDefaultAnimationControl_getSkeletonMapper(Node_1418dfee0* node)
{
    Node_1418dfee0* inner = node->unkB8;
    if (inner == 0)
        return 0;
    return ((Inner_1418dfee0*)inner)->unk10;
}
}   // namespace f4m_1418dfee0

// @f4 0x1418dffb0
// hkaDefaultAnimationControl::getNumberOfTransformTracks   hkadefaultanimationcontrol.cpp:337
namespace f4m_1418dffc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    uint8_t pad40[0x78];
    Object4* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};


int hkaDefaultAnimationControl_getNumberOfTransformTracks(Object* apArg1)
{
    if (apArg1->mb8 == 0)
    {
        return apArg1->m38->m18->m18;
    }
    return apArg1->mb8->m40;
}
}   // namespace f4m_1418dffc0

// @f4 0x1418dffe0
// hkaDefaultAnimationControl::getNumberOfFloatTracks   hkadefaultanimationcontrol.cpp:342
namespace f4m_1418dfff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int hkaDefaultAnimationControl_getNumberOfFloatTracks(Object* apArg1)
{
    return apArg1->m38->m18->m1c;
}
}   // namespace f4m_1418dfff0

// @f4 0x1418e0000
// hkaDefaultAnimationControl::getNumTransformTrackToBoneIndices   hkadefaultanimationcontrol.cpp:347
namespace f4m_1418e0010 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    uint8_t pad40[0x78];
    Object3* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};


int hkaDefaultAnimationControl_getNumTransformTrackToBoneIndices(Object* apArg1)
{
    if (apArg1->mb8 == 0)
    {
        return apArg1->m38->m28;
    }
    return apArg1->mb8->m40;
}
}   // namespace f4m_1418e0010

// @f4 0x1418e0020
// hkaDefaultAnimationControl::getTransformTrackToBoneIndices   hkadefaultanimationcontrol.cpp:352
namespace f4m_1418e0030 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    uint8_t pad40[0x78];
    Object3* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* hkaDefaultAnimationControl_getTransformTrackToBoneIndices(Object* apArg1)
{
    if (apArg1->mb8 == 0)
    {
        return apArg1->m38->m20;
    }
    return apArg1->mb8->m38;
}
}   // namespace f4m_1418e0030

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

// @f4 0x1418e0210
// hkaDefaultAnimationControl::samplePartialTracks   hkadefaultanimationcontrol.cpp:399
namespace f4m_1418e0220 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkQsTransformf;

struct TrackDispatcher {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(float reference, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights);
};

struct AnimationTarget {
    uint8_t unknown000[0x18];
    TrackDispatcher* unknown018;
};

struct hkaDefaultAnimationControl {
    uint8_t unknown000[0x10];
    float unknown010;
    uint8_t unknown014[0x24];
    AnimationTarget* unknown038;
};

void hkaDefaultAnimationControl_samplePartialTracks(const hkaDefaultAnimationControl* object, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights)
{
    TrackDispatcher* dispatcher = object->unknown038->unknown018;
    dispatcher->unknown028(object->unknown010, trackCount, transforms, count, weights);
}
}   // namespace f4m_1418e0220

// @f4 0x1418e0250
// hkaDefaultAnimationControl::getExtractedMotionDeltaReferenceFrame   hkadefaultanimationcontrol.cpp:410
namespace f4m_1418e0260 {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkBool
{
public:
    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};

    hkEnum<AnimationType, int> m_type;
    float m_duration;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapExtractedMotion(const hkQsTransformf& deltaMotionIn, hkQsTransformf& deltaMotionOut) const;
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

    static void* operator new(size_t nbytes) throw();
    static void operator delete(void* p, size_t nbytes);

    hkRefPtr<const hkaSkeletonMapper> m_mapper;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
protected:
    void getExtractedMotionDeltaReferenceFrameInternal(float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmountLocalTime, float cropEndAmountLocalTime) const;

public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// The extracted motion over deltaTime within the crop, mapped through the skeleton mapper when there is one.
// src: PC_PDB_2019 0x1418e0260
void hkaDefaultAnimationControl::getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    hkQsTransformf deltaMotion;
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
    if (!m_mapper)
        deltaMotionOut = deltaMotion;
    else
        m_mapper->m_mapper.m_pntr->mapExtractedMotion(deltaMotion, deltaMotionOut);
}
}   // namespace f4m_1418e0260

// @f4 0x1418e04f0
// hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator>::~hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418e0500 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e0500)

struct hkMemoryAllocator_1418e0500 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418e0500 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e0500 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e0500*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e0500<Elem_1418e0500>;
}   // namespace f4m_1418e0500

// @f4 0x1418e0560
// hkaDefaultAnimationControl::operator delete   hkadefaultanimationcontrol.h:24
namespace f4m_1418e0570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaDefaultAnimationControl_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e0570

// @f4 0x1418e05b0
// hkaDefaultAnimationControlMapperData::operator delete   hkadefaultanimationcontrol.h:221
namespace f4m_1418e05c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaDefaultAnimationControlMapperData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e05c0

// @f4 0x1418e0600
// hkRefPtr<hkaAnimationBinding const >::operator=   hkrefptr.inl:109
namespace f4m_1418e0610 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418e0610 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e0610
template <>
void hkRefPtr<Obj_1418e0610>::operator=(Obj_1418e0610* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418e0610

// @f4 0x1418e06a0
// hkaDefaultAnimationControl::`scalar deleting destructor'
namespace f4m_1418e06b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaDefaultAnimationControl_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418e06b0(hkObj* self, uint32_t flags) {
    hkaDefaultAnimationControl_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418e06b0

// @f4 0x1418e0700
// hkaDefaultAnimationControlMapperData::`scalar deleting destructor'
namespace f4m_1418e0710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaDefaultAnimationControlMapperData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418e0710(hkObj* self, uint32_t flags) {
    hkaDefaultAnimationControlMapperData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418e0710

// @f4 0x1418e0760
// hkArrayBase<hkaDefaultAnimationControlListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418e0770 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418e0770

// @f4 0x1418e07d0
// hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418e07e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e07e0)

struct hkMemoryAllocator_1418e07e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418e07e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e07e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e07e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e07e0<Elem_1418e07e0>;
}   // namespace f4m_1418e07e0
