#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419ab940
// hkaAnimationControl::sampleTracks   hkaanimationcontrol.cpp:156
namespace f4m_1419ab950 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    float m10; // +0x10
    uint8_t pad14[0x24];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(float, void*, void*);
};


void hkaAnimationControl_sampleTracks(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m38->m18->vf4(apArg1->m10, apArg2, apArg3);
}
}   // namespace f4m_1419ab950

// @f4 0x1419ab970
// hkaAnimationControl::samplePartialTracks   hkaanimationcontrol.cpp:166
namespace f4m_1419ab980 {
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

void hkaAnimationControl_samplePartialTracks(const hkaDefaultAnimationControl* object, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights)
{
    TrackDispatcher* dispatcher = object->unknown038->unknown018;
    dispatcher->unknown028(object->unknown010, trackCount, transforms, count, weights);
}
}   // namespace f4m_1419ab980

// @f4 0x1419ab9b0
// hkaAnimationControl::setAnimationBinding   hkaanimationcontrol.cpp:49
namespace f4m_1419ab9c0 {
struct Object;

struct Object
{
    char pad0[0x38];
    void* m38; // +0x38
};


void hkaAnimationControl_initWeights(void*);

struct HkReferencedObject
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* __restrict o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void hkaAnimationControl_setAnimationBinding(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m38)[0] != 0)
    {
        HkRemoveReference((apArg1->m38));
    }
    apArg1->m38 = apArg2;
    hkaAnimationControl_initWeights(apArg1);
}
}   // namespace f4m_1419ab9c0

// @f4 0x1419aba50
// hkaAnimationControl::addAnimationControlListener   hkaanimationcontrol.cpp:55
namespace f4m_1419aba60 {
// src: PC_PDB_2019 0x1419aba60

extern char hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reserveMore(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array_1419aba60
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
struct Owner_1419aba60
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    Array_1419aba60 m_listeners;  // 40
    float m_motionTrackWeight;    // 50
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void hkaAnimationControl_addAnimationControlListener(Owner_1419aba60* self, void* listener)
{
    Array_1419aba60& a = self->m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace f4m_1419aba60

// @f4 0x1419abb10
// hkaAnimationControl::hasExtractedMotion   hkaanimationcontrol.cpp:68
namespace f4m_1419abb20 {
// src: PC_PDB_2019 0x1419abb20
class hkaAnimationControl {
public:
    bool hasExtractedMotion() const;
};

bool hkaAnimationControl::hasExtractedMotion() const
{
    void* binding = *(void**)((char*)this + 0x38);
    return binding != 0 &&
        *(void**)((char*)(*(void**)((char*)binding + 0x18)) + 0x20) != 0;
}
}   // namespace f4m_1419abb20

// @f4 0x1419abb30
// hkaAnimationControl::getExtractedMotionDeltaReferenceFrame   hkaanimationcontrol.cpp:73
namespace f4m_1419abb40 {
// src: PC_PDB_2019 0x1419abb40

class hkQsTransformf;

class hkaAnimationControl
{
public:
    virtual void getExtractedMotionDeltaReferenceFrame(
        float deltaTime, hkQsTransformf& deltaMotionOut) const;

protected:
    void getExtractedMotionDeltaReferenceFrameInternal(
        float deltaTime, hkQsTransformf& deltaMotionOut, float fromTime, float toTime) const;
};

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrame(
    float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotionOut, 0.0f, 0.0f);
}
}   // namespace f4m_1419abb40

// @f4 0x1419abb50
// hkaAnimationControl::getNumberOfTransformTracks   hkaanimationcontrol.cpp:99
namespace f4m_1419abb60 {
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
    uint8_t pad0[0x18];
    int m18; // +0x18
};


int hkaAnimationControl_getNumberOfTransformTracks(Object* apArg1)
{
    return apArg1->m38->m18->m18;
}
}   // namespace f4m_1419abb60

// @f4 0x1419abb70
// hkaAnimationControl::getNumberOfFloatTracks   hkaanimationcontrol.cpp:107
namespace f4m_1419abb80 {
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


int hkaAnimationControl_getNumberOfFloatTracks(Object* apArg1)
{
    return apArg1->m38->m18->m1c;
}
}   // namespace f4m_1419abb80

// @f4 0x1419abb90
// hkaAnimationControl::getNumTransformTrackToBoneIndices   hkaanimationcontrol.cpp:114
namespace f4m_1419abba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hkaAnimationControl_getNumTransformTrackToBoneIndices(Object* apArg1)
{
    return apArg1->m38->m28;
}
}   // namespace f4m_1419abba0

// @f4 0x1419abba0
// hkaAnimationControl::getTransformTrackToBoneIndices   hkaanimationcontrol.cpp:121
namespace f4m_1419abbb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* hkaAnimationControl_getTransformTrackToBoneIndices(Object* apArg1)
{
    return apArg1->m38->m20;
}
}   // namespace f4m_1419abbb0

// @f4 0x1419abbb0
// hkaAnimationControl::getNumFloatTrackToFloatSlotIndices   hkaanimationcontrol.cpp:128
namespace f4m_1419abbc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


int hkaAnimationControl_getNumFloatTrackToFloatSlotIndices(Object* apArg1)
{
    return apArg1->m38->m38;
}
}   // namespace f4m_1419abbc0

// @f4 0x1419abbc0
// hkaAnimationControl::getFloatTrackToFloatSlotIndices   hkaanimationcontrol.cpp:135
namespace f4m_1419abbd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* hkaAnimationControl_getFloatTrackToFloatSlotIndices(Object* apArg1)
{
    return apArg1->m38->m30;
}
}   // namespace f4m_1419abbd0

// @f4 0x1419abbd0
// hkaAnimationControl::getNumPartitionIndices   hkaanimationcontrol.cpp:142
namespace f4m_1419abbe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48; // +0x48
};


int hkaAnimationControl_getNumPartitionIndices(Object* apArg1)
{
    return apArg1->m38->m48;
}
}   // namespace f4m_1419abbe0

// @f4 0x1419abbe0
// hkaAnimationControl::getPartitionIndices   hkaanimationcontrol.cpp:149
namespace f4m_1419abbf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* hkaAnimationControl_getPartitionIndices(Object* apArg1)
{
    return apArg1->m38->m40;
}
}   // namespace f4m_1419abbf0

// @f4 0x1419abbf0
// hkaAnimationControl::getSkeletonMapper   hkaanimationcontrol.cpp:175
namespace f4m_1419abc00 {
// src: PC_PDB_2019 0x1419abc00

// hkaAnimationControl::getSkeletonMapper - virtual slot 17.
// The control has no skeleton mapper to hand out here, so it returns null.

class hkaSkeletonMapper;

class hkaAnimationControl
{
public:
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;
};

const hkaSkeletonMapper* hkaAnimationControl::getSkeletonMapper() const
{
    return 0;
}
}   // namespace f4m_1419abc00

// @f4 0x1419abc00
// hkaAnimationControl::getExtractedMotionDeltaReferenceFrameInternal   hkaanimationcontrol.cpp:78
namespace f4m_1419abc10 {
// src: PC_PDB_2019 0x1419abc10

extern __m128 DAT_143828480;    // the unit scale triple
extern __m128 DAT_143828650;    // the identity rotation

struct hkVector4f
{
    __m128 m_quad;
};

struct hkQuaternionf
{
    __m128 m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 0x00
    hkQuaternionf m_rotation;   // 0x10
    hkVector4f m_scale;         // 0x20

    void setIdentity()
    {
        m_translation.m_quad = _mm_setzero_ps();
        m_rotation.m_vec = DAT_143828650;
        m_scale.m_quad = DAT_143828480;
    }
};

class hkaAnimation;

// An animation samples the motion delta between two times.
class hkaAnimation
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void getExtractedMotionDelta( float localTime, float futureLocalTime, int loops,
                                          hkQsTransformf& deltaMotionOut, float cropStartAmount,
                                          float cropEndAmount ) const;
};

class hkaAnimationBinding
{
public:
    void* m_vtable;                     // 0x00
    int m_referenceCount;               // 0x08
    int m_pad0c;                        // 0x0c
    void* m_pad10;                      // 0x10
    const hkaAnimation* m_animation;    // 0x18
};

struct hkArrayStub
{
    void* m_data;       // 0x00
    int m_size;         // 0x08
    int m_capacity;     // 0x0c
};

class hkaAnimationControl
{
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void getFutureLocalTimeAndNumLoops( float deltaTime, float& futureLocalTime, int& loops ) const;

    void getExtractedMotionDeltaReferenceFrameInternal( float deltaTime, hkQsTransformf& deltaMotionOut,
                                                        float cropStartAmount, float cropEndAmount ) const;

    int m_referenceCount;                    // 0x08
    float m_pad0c;                           // 0x0c
    float m_localTime;                       // 0x10
    float m_weight;                          // 0x14
    hkArrayStub m_transformTrackWeights;     // 0x18
    hkArrayStub m_floatTrackWeights;         // 0x28
    const hkaAnimationBinding* m_binding;    // 0x38
    hkArrayStub m_listeners;                 // 0x40
    float m_motionTrackWeight;               // 0x50
};

bool hkaAnimationControl_hasExtractedMotion( const hkaAnimationControl* pControl );  // hkaAnimationControl::hasExtractedMotion

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrameInternal(
    float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmount, float cropEndAmount ) const
{
    if ( !hkaAnimationControl_hasExtractedMotion( this ) )
    {
        deltaMotionOut.setIdentity();
        return;
    }

    float futureLocalTime;
    int loops;
    getFutureLocalTimeAndNumLoops( deltaTime, futureLocalTime, loops );

    const hkaAnimation* animation = m_binding->m_animation;
    animation->getExtractedMotionDelta( m_localTime, futureLocalTime, loops, deltaMotionOut,
                                        cropStartAmount, cropEndAmount );
}
}   // namespace f4m_1419abc10

// @f4 0x1419abcc0
// hkaAnimationControl::initWeights   hkaanimationcontrol.cpp:34
namespace f4m_1419abcd0 {
// src: PC_PDB_2019 0x1419abcd0

class hkaAnimationBinding;
class hkaAnimationControl;

class hkaAnimation
{
public:
    virtual ~hkaAnimation() {}
    int m_reserved08[4];                 // 0x08 .. 0x18
    int m_numTransformTracks;            // 0x18
    int m_numFloatTracks;                // 0x1c
};

class hkaAnimationBinding
{
public:
    virtual ~hkaAnimationBinding() {}
    char m_reserved08[0x10];             // 0x08 .. 0x18
    hkaAnimation const* m_animation;     // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                              // 0x10
    float m_weight;                                                 // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights; // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;     // 0x28
    hkaAnimationBinding const* m_binding;                           // 0x38
    hkArray<hkaAnimationControl*, hkContainerHeapAllocator> m_listeners;      // 0x40
    float m_motionTrackWeight;                                      // 0x50

protected:
    void initWeights();
};

void hkaAnimationControl::initWeights()
{
    if (m_binding)
    {
        m_transformTrackWeights.reserve(16);
        m_transformTrackWeights.setSize(m_binding->m_animation->m_numTransformTracks, (unsigned char)0xff);
        m_floatTrackWeights.reserve(16);
        m_floatTrackWeights.setSize(m_binding->m_animation->m_numFloatTracks, (unsigned char)0xff);
    }
}
}   // namespace f4m_1419abcd0

// @f4 0x1419ac040
// hkaAnimationControl::`scalar deleting destructor'
namespace f4m_1419ac050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnimationControl_dtor(void* self);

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

hkObj* target_1419ac050(hkObj* self, uint32_t flags) {
    hkaAnimationControl_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419ac050
