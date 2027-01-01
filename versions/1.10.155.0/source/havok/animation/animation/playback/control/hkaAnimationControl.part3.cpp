#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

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
