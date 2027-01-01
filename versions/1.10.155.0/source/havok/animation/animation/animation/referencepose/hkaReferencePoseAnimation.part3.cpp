#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>

// @f4 0x1419ae580
// hkaReferencePoseAnimation::sampleTracks   hkareferenceposeanimation.cpp:42
namespace f4m_1419ae590 {
class hkaReferencePoseAnimation
{
public:
    virtual void hkaReferencePoseAnimation_sampleTracks(float time, void* transformTracksOut, float* floatTracksOut) const;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void sampleTracks(float time, int numTransformTracks, void* transformTracksOut, int numFloatTracks, float* floatTracksOut) const = 0;

    uint64_t unk8;
    uint64_t unk10;
    int m_numTransformTracks;
    int m_numFloatTracks;
};

void hkaReferencePoseAnimation::hkaReferencePoseAnimation_sampleTracks(float time, void* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numTransformTracks, transformTracksOut, m_numFloatTracks, floatTracksOut);
}
}   // namespace f4m_1419ae590

// @f4 0x1419ae5b0
// hkaReferencePoseAnimation::samplePartialTracks   hkareferenceposeanimation.cpp:48
namespace f4m_1419ae5c0 {
struct SubObject_1419ae5c0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
};

struct MainObject_1419ae5c0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    SubObject_1419ae5c0* unk38;       
};

struct Context_1419ae5c0 {
    MainObject_1419ae5c0* object;     
    uint32_t size;                    
};

void hkaReferencePoseAnimation_samplePartialWithDataChunks(uint32_t arg1, uint32_t arg2, void* arg3, void* arg4,
                   Context_1419ae5c0* context, uint32_t arg6, void* arg7, void* arg8);

void hkaReferencePoseAnimation_samplePartialTracks(MainObject_1419ae5c0* object, void* arg2, uint32_t arg3,
                   void* arg4, uint32_t arg5, void* arg6)
{
    SubObject_1419ae5c0* __restrict sub = object->unk38;
    Context_1419ae5c0 context;
    context.object = object;
    context.size = 0x40;
    hkaReferencePoseAnimation_samplePartialWithDataChunks(arg3, arg5, sub->unk38, sub->unk48, &context, 1, arg4, arg6);
}
}   // namespace f4m_1419ae5c0

// @f4 0x1419ae610
// hkaReferencePoseAnimation::sampleIndividualTransformTracks   hkareferenceposeanimation.cpp:73
namespace f4m_1419ae620 {
// src: PC_PDB_2019 0x1419ae620
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: __m128 m_vec; };
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkQsTransformf* m_referencePose; // hkArray data, 0x38
};

class hkaReferencePoseAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const;
    char pad[0x10];
    int m_numberOfTransformTracks; // 0x18
    char pad1c[0x1c];
    const hkaSkeleton* m_skeleton; // hkRefPtr, 0x38
};

void hkaReferencePoseAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const
{
    for (unsigned int i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks)
        {
            const hkQsTransformf& src = m_skeleton->m_referencePose[track];
            transformOut[i].m_translation.m_quad = src.m_translation.m_quad;
            transformOut[i].m_rotation.m_vec = src.m_rotation.m_vec;
            transformOut[i].m_scale.m_quad = src.m_scale.m_quad;
        }
    }
}
}   // namespace f4m_1419ae620

// @f4 0x1419ae680
// hkaReferencePoseAnimation::sampleIndividualFloatTracks   hkareferenceposeanimation.cpp:57
namespace f4m_1419ae690 {
// Havok: samples the float tracks of a reference-pose animation, which are the skeleton's reference floats.

// src: Havok (class name)
template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    long m_memSizeAndRefCount;  // src: Havok
};

struct hkaBone;              // src: Havok
struct hkQsTransform;        // src: Havok
struct hkaAnnotationTrack;   // src: Havok

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;               // src: Havok (hkStringPtr)
    hkArray<int16_t> m_parentIndices; // src: Havok
    hkArray<hkaBone> m_bones;         // src: Havok
    hkArray<hkQsTransform> m_referencePose;  // src: Havok
    hkArray<float> m_referenceFloats; // src: Havok
};

// src: Havok (class name)
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;                     // src: Havok
    float m_duration;               // src: Havok
    int m_numberOfTransformTracks;  // src: Havok
    int m_numberOfFloatTracks;      // src: Havok
    void* m_extractedMotion;        // src: Havok
    hkArray<hkaAnnotationTrack> m_annotationTracks;  // src: Havok
};

// src: Havok (class name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const;

    const hkaSkeleton* m_skeleton;  // src: Havok
};

// src: PC_PDB_2019 0x1419ae690
void hkaReferencePoseAnimation::sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const
{
    for (uint32_t i = 0; i < numTracks; i++) {
        int16_t track = tracks[i];
        if (track >= 0 && track < m_numberOfFloatTracks) {
            out[i] = m_skeleton->m_referenceFloats.m_data[track];
        }
    }
}
}   // namespace f4m_1419ae690

// @f4 0x1419ae7d0
// hkaReferencePoseAnimation::getNumDataChunks   hkareferenceposeanimation.cpp:90
namespace f4m_1419ae7e0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkaReferencePoseAnimation_getNumDataChunks()
{
    return 1;
}
}   // namespace f4m_1419ae7e0

// @f4 0x1419ae7e0
// hkaReferencePoseAnimation::getDataChunks   hkareferenceposeanimation.cpp:102
namespace f4m_1419ae7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


void hkaReferencePoseAnimation_getDataChunks(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    apArg4->m0 = apArg1;
    apArg4->m8 = 0x40;
}
}   // namespace f4m_1419ae7f0

// @f4 0x1419ae800
// hkaReferencePoseAnimation::getMaxSizeOfCombinedDataChunks   hkareferenceposeanimation.cpp:122
namespace f4m_1419ae810 {
struct Obj_1419ae810
{
    int hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks();
};

int Obj_1419ae810::hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks()
{
    return 0x40;
}
}   // namespace f4m_1419ae810

// @f4 0x1419ae810
// hkaReferencePoseAnimation::samplePartialWithDataChunks   hkareferenceposeanimation.cpp:140
namespace f4m_1419ae820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

struct hkaAnimation
{
    struct DataChunk
    {
        const uint8_t* m_data;
        uint32_t m_size;
    };

    void* m_vtable;
    uint32_t m_memSizeAndFlags;
    int32_t m_referenceCount;
    int32_t m_type;
    float m_duration;
    int32_t m_numberOfTransformTracks;
    int32_t m_numberOfFloatTracks;
};

struct hkMonitorStreamTimerCommand
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkaReferencePoseAnimation : hkaAnimation
{
    static void samplePartialWithDataChunks(
        int maxNumTransformTracks,
        int maxNumFloatTracks,
        hkQsTransformf const* referenceBones,
        float const* referenceFloats,
        hkaAnimation::DataChunk const* dataChunks,
        int numDataChunks,
        hkQsTransformf* transformTracksOut,
        float* floatTracksOut);
};

static inline void hkMemCpy16(void* dst, const void* src, uint32_t numQuadWords)
{
    const __m128* s = static_cast<const __m128*>(src);
    __m128* d = static_cast<__m128*>(dst);
    if (numQuadWords)
    {
        do
        {
            *d++ = *s++;
        } while (--numQuadWords);
    }
}

static inline void hkMemCpy4(void* dst, const void* src, int numWords)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = static_cast<uint32_t*>(dst);
    for (int i = 0; i < numWords; ++i)
    {
        *d++ = *s++;
    }
}

// src: PC_PDB_2019 0x1419ae820
void hkaReferencePoseAnimation::samplePartialWithDataChunks(
    int maxNumTransformTracks,
    int maxNumFloatTracks,
    hkQsTransformf const* referenceBones,
    float const* referenceFloats,
    hkaAnimation::DataChunk const* dataChunks,
    int numDataChunks,
    hkQsTransformf* transformTracksOut,
    float* floatTracksOut)
{
    (void)numDataChunks;
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = "TtSampleRefPoseChunk";
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }

    const hkaAnimation* anim = reinterpret_cast<const hkaAnimation*>(dataChunks->m_data);
    if (anim->m_numberOfTransformTracks > 0)
    {
        hkMemCpy16(transformTracksOut, referenceBones, static_cast<uint32_t>(static_cast<int64_t>(maxNumTransformTracks) * 3));
    }

    if (anim->m_numberOfFloatTracks > 0)
    {
        if (maxNumFloatTracks > 0)
            hkMemCpy4(floatTracksOut, referenceFloats, maxNumFloatTracks);
    }

    char* end2 = stream->m_end;
    if (end2 < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(end2);
        timer->m_commandAndMonitor = DAT_142c630d0;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}
}   // namespace f4m_1419ae820

// @f4 0x1419aea30
// hkaAnimation::hkaAnimation   hkaanimation.inl:10
namespace f4m_1419aea40 {
// src: PC_PDB_2019 0x1419aea40
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void addReference() const;
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {};
struct hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
    hkaAnimation();
    virtual ~hkaAnimation();

    AnimationType m_type;                                // +0x10
    float m_duration;                                    // +0x14
    int m_numberOfTransformTracks;                       // +0x18
    int m_numberOfFloatTracks;                           // +0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion; // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // +0x28
};

hkaAnimation::hkaAnimation() : m_type(HK_UNKNOWN_ANIMATION), m_duration(0.0f)
{
    m_numberOfTransformTracks = 0;
    m_numberOfFloatTracks = 0;
    m_extractedMotion = 0;
}
}   // namespace f4m_1419aea40

// @f4 0x1419af4b0
// hkaAnimation::getExtractedMotionDeltaReferenceFrame   hkaanimation.inl:83
namespace f4m_1419af4c0 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimation.h and hkaAnimation.inl,
// Animation/Animation/Motion/hkaAnimatedReferenceFrame.h, Common/Base/Object/hkBaseObject.h,
// Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and hkRefPtr.inl,
// Common/Base/Math/Header/hkMathHeaderAliases1.h, Common/Base/Types/hkBaseTypes.h

typedef float hkFloat32;
typedef hkFloat32 hkReal;
typedef unsigned int hkUint32;

class hkClass;
class hkQsTransformf;
typedef hkQsTransformf hkQsTransform;

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* operator->() const { return m_pntr; }

private:
    TYPE* m_pntr;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}

    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    virtual const hkClass* getClassType() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    hkUint32 m_memSizeAndRefCount;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(hkReal time, hkQsTransform& motionOut) const = 0;
    virtual void getDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut,
                                        hkReal cropStartAmount, hkReal cropEndAmount) const = 0;
};

class hkaAnimation : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1419af4c0
    void getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut,
                                               hkReal cropStartAmount, hkReal cropEndAmount) const;

    uint8_t unknown010[0x10];
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
};

// src: PC_PDB_2019 0x1419af4c0 (function name)
void hkaAnimation::getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops,
                                                         hkQsTransform& deltaMotionOut, hkReal cropStartAmount,
                                                         hkReal cropEndAmount) const
{
    return m_extractedMotion->getDeltaReferenceFrame(time, nextTime, loops, deltaMotionOut, cropStartAmount,
                                                     cropEndAmount);
}
}   // namespace f4m_1419af4c0

// @f4 0x1419af4c0
// hkaAnimation::getExtractedMotionReferenceFrame   hkaanimation.inl:78
namespace f4m_1419af4d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hkaAnimation_getExtractedMotionReferenceFrame(Object* apArg1)
{
    apArg1->m20->vf4();
}
}   // namespace f4m_1419af4d0

// @f4 0x1419af510
// hkaReferencePoseAnimation::setSkeleton   hkareferenceposeanimation.inl:41
namespace f4m_1419af520 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};



struct HkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        int oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff & (oldVal + 1)) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        int32_t oldVal, newVal;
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

void hkaReferencePoseAnimation_setSkeleton(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m38)[0])
    {
        HkRemoveReference((&apArg1->m38)[0]);
    }
    (&apArg1->m38)[0] = apArg2;
}
}   // namespace f4m_1419af520
