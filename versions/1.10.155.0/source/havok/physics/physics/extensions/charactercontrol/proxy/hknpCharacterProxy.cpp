#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <Windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a6c090
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141a6c0a0 {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a6c0a0
__m128 quadCos_141a6c0a0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_141a6c0a0

// @f4 0x141a6c1c0
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141a6c1d0 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl_141a6c1d0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141a6c1d0
namespace hkMath {
float cos_141a6c1d0(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_141a6c1d0(rr));
}

}  // namespace hkMath
}   // namespace f4m_141a6c1d0

// @f4 0x141a6dfb0
// hknpCharacterProxy::applyDeferredUpdates   hknpcharacterproxy.cpp:686
namespace f4m_141a6dfc0 {
extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142e00118[];
extern const char DAT_142c630d0[];
extern void* imp_TlsGetValue;

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpWorld
{
    uint8_t pad0[0x38];
    void* m_solver;
};

struct hknpCharacterProxyInternals
{
    uint8_t pad0[1];
};

struct ProfileScope_141a6dfc0
{
    const char* m_name;
    uint32_t m_ticks;
    uint8_t pad0c[4];
};

struct ProfileContext_141a6dfc0
{
    uint8_t pad0[8];
    ProfileScope_141a6dfc0* m_current;
    uint8_t pad10[8];
    ProfileScope_141a6dfc0* m_end;
};

struct ObjectInteraction_141a6dfc0
{
    hknpBodyId m_bodyId;
    uint8_t pad04[0xc];
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hkArrayBaseObjectInteraction
{
    ObjectInteraction_141a6dfc0* m_data;
    int32_t m_count;
    int32_t m_capacity;
};

struct hkArrayObjectInteraction
{
    hkArrayBaseObjectInteraction m_base;
};

void hknpWorld_applyBodyImpulseAt(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);
hknpCharacterProxyInternals* hknpCharacterProxy_getInternals(hknpCharacterProxyInternals* proxy);
void hknpCharacterProxyInternals_updatePhantom(hknpCharacterProxyInternals* internals);

class hknpCharacterProxy
{
public:
    void applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions);

    uint8_t pad0[0x38];
    hknpWorld* m_world;
};

static inline void* TlsGetValue_141a6dfc0(uint32_t index)
{
    return ((void* (__stdcall *)(uint32_t))imp_TlsGetValue)(index);
}

static inline void PushScope_141a6dfc0(ProfileContext_141a6dfc0* context, const char* name)
{
    ProfileScope_141a6dfc0* scope = context->m_current;
    if (scope < context->m_end)
    {
        scope->m_name = name;
        uint64_t ticks = __rdtsc();
        scope->m_ticks = (uint32_t)ticks;
        context->m_current = scope + 1;
    }
}

// src: PC_PDB_2019 0x141a6dfc0
void hknpCharacterProxy::applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions)
{
    ProfileContext_141a6dfc0* context = (ProfileContext_141a6dfc0*)TlsGetValue_141a6dfc0(hkMonitorStream_m_instance);
    PushScope_141a6dfc0(context, DAT_142e00118);

    for (int32_t index = 0; index < objectInteractions.m_base.m_count; ++index)
    {
        ObjectInteraction_141a6dfc0* interaction = &objectInteractions.m_base.m_data[index];
        hknpWorld_applyBodyImpulseAt(m_world, interaction->m_bodyId, interaction->m_impulse, interaction->m_position);
    }

    hknpCharacterProxyInternals* internals = hknpCharacterProxy_getInternals((hknpCharacterProxyInternals*)this);
    hknpCharacterProxyInternals_updatePhantom(internals);

    context = (ProfileContext_141a6dfc0*)TlsGetValue_141a6dfc0(hkMonitorStream_m_instance);
    PushScope_141a6dfc0(context, DAT_142c630d0);
}
}   // namespace f4m_141a6dfc0

// @f4 0x141a6e0c0
// hknpCharacterProxy::setShape   hknpcharacterproxy.cpp:875
namespace f4m_141a6e0d0 {
extern const hkTransformf DAT_143828620;

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;                                       // 20
    virtual int calcSize() const;                                      // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const; // 30

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
};

class hknpWorld
{
public:
    void setBodyShape(hknpBodyId bodyId, const hknpShape* shape);
};

class hknpCharacterProxyInternals;

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct Contact
    {
        char m_pad[0x40];
    };

    void setShape(const hknpShape* shape);

    hkArray<Contact> m_manifold;          // +0x10
    const hknpShape* m_shape;             // +0x20
    unsigned __int64 m_userData;          // +0x28
    hknpBodyId m_bodyId;                  // +0x30
    unsigned int m_collisionFilterInfo;   // +0x34
    hknpWorld* m_world;                   // +0x38
    hkTransformf m_transform;             // +0x40
    hkAabb m_aabb;                        // +0x80

protected:
    static hknpCharacterProxyInternals* __cdecl getInternals(hknpCharacterProxy* proxy);
};

class hknpCharacterProxyInternals
{
public:
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const;
    void fireShapeChanged(const hknpShape* shape) const;
};

// src: PC_PDB_2019 0x141a6e0d0
void hknpCharacterProxy::setShape(const hknpShape* shape)
{
    shape->addReference();
    if (m_bodyId.isValid())
    {
        m_world->setBodyShape(m_bodyId, shape);
    }
    if (m_shape)
    {
        m_shape->removeReference();
    }
    m_shape = shape;
    shape->calcAabb(DAT_143828620, m_aabb);

    hknpCharacterProxyInternals* internals = getInternals(this);
    for (int i = 0; i < m_manifold.getSize(); ++i)
    {
        internals->fireContactRemoved(m_manifold[i]);
    }
    m_manifold.clear();
    internals->fireShapeChanged(shape);
}
}   // namespace f4m_141a6e0d0

// @f4 0x141a6e250
// hknpCharacterProxy::getInternals   hknpcharacterproxy.cpp:97
namespace f4m_141a6e260 {
// src: PC_PDB_2019 0x141a6e260  static hknpCharacterProxyInternals* hknpCharacterProxy::getInternals(hknpCharacterProxy* proxy)
struct hknpCharacterProxy_getInternals
{
    hknpCharacterProxy_getInternals();
};

hknpCharacterProxy_getInternals::hknpCharacterProxy_getInternals()
{
}
}   // namespace f4m_141a6e260

// @f4 0x141a6e260
// hknpCharacterProxyInternals::QueryCollector::QueryCollector   hknpcharacterproxy.cpp:407
namespace f4m_141a6e270 {
extern void* const DAT_142c4a7d8[];
extern void* const DAT_142e00038[];
extern __m128 DAT_143828670;

struct QueryInput_141a6e270
{
    uint64_t unk00;                     
    uint32_t value;                     
};

struct QueryCollector_141a6e270
{
    void* vfptr;                        
    uint32_t unk08;                     
    __m128 unk10;                       
    void* items;                        
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint64_t storage[8];                
    const QueryInput_141a6e270* source; 
    void* context;                      
    uint8_t flags;                      
};

QueryCollector_141a6e270* hknpCharacterProxyInternals_QueryCollector_ctor(QueryCollector_141a6e270* self,
                                         const QueryInput_141a6e270* input,
                                         void* context,
                                         uint8_t flags)
{
    self->vfptr = (void*)DAT_142c4a7d8;
    self->unk08 = 0;
    (&self->unk10)[0] = DAT_143828670;
    self->vfptr = (void*)DAT_142e00038;
    self->unk28 = 0;
    self->unk2c = 0x80000004;
    (&self->items)[0] = self->storage;
    self->source = input;
    (&self->context)[0] = context;
    (&self->flags)[0] = flags;
    self->unk08 = self->source->value;
    return self;
}
}   // namespace f4m_141a6e270

// @f4 0x141a6e2d0
// hknpCharacterProxyInternals::QueryCollector::addHit   hknpcharacterproxy.cpp:414
namespace f4m_141a6e2e0 {
// src: PC_PDB_2019 0x141a6e2e0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

template <class T> class hkArray
{
public:
    T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        return m_data[m_size++];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpMaterial
{
    char pad00[0x10];
    unsigned char m_triggerType; // +0x10
    char pad11[0x3f];
};

class hknpMaterialLibrary
{
public:
    char pad00[0x28];
    hknpMaterial* m_entries; // +0x28
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;          // +0x00
        unsigned short m_shapeMaterialId; // +0x04
        unsigned short pad06;
        unsigned int m_shapeKey;      // +0x08
        char pad0c[0x0c];
    };
    float m_position[4];
    float m_normal[4];
    float m_fraction;       // +0x20
    char pad24[4];
    BodyInfo m_queryBodyInfo; // +0x28
    BodyInfo m_hitBodyInfo;   // +0x40
    int m_queryType;
    unsigned int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void Fn02();
    virtual void addHit(const hknpCollisionResult& hit); // slot 3
    char pad08[0x18];
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}
    char m_bool;
};

namespace hknpCharacterProxyInternals {

struct TriggerHit
{
    TriggerHit(hknpBodyId bodyId, unsigned int shapeKey, bool type, float fraction)
        : m_bodyId(bodyId), m_shapeKey(shapeKey), m_type(type), m_fraction(fraction) {}
    hknpBodyId m_bodyId;
    unsigned int m_shapeKey;
    hkBool m_type;
    float m_fraction;
};

class QueryCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    hkArray<TriggerHit> m_triggerHits;    // +0x20 (inplace 4)
    TriggerHit m_storage[4];
    hknpAllHitsCollector* m_collector;    // +0x70
    const hknpMaterialLibrary* m_materialLibrary; // +0x78
    bool m_collectTriggerHits;            // +0x80
};

void QueryCollector::addHit(const hknpCollisionResult& hit)
{
    const hknpMaterial& material = m_materialLibrary->m_entries[hit.m_hitBodyInfo.m_shapeMaterialId];
    if (material.m_triggerType == 0)
    {
        m_collector->addHit(hit);
        return;
    }
    if (m_collectTriggerHits)
        new (&m_triggerHits.expandOne()) TriggerHit(hit.m_hitBodyInfo.m_bodyId, hit.m_hitBodyInfo.m_shapeKey, true, hit.m_fraction);
}

}
}   // namespace f4m_141a6e2e0

// @f4 0x141a6e380
// hknpCharacterProxyInternals::QueryCollector::hasHit   hknpcharacterproxy.cpp:431
namespace f4m_141a6e390 {
struct Object_141a6e390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct Holder_141a6e390 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object_141a6e390* object;   
};

void hknpCharacterProxyInternals_QueryCollector_hasHit(Holder_141a6e390* holder)
{
    holder->object->unk20();
}
}   // namespace f4m_141a6e390

// @f4 0x141a6e3a0
// hknpCharacterProxyInternals::QueryCollector::getNumHits   hknpcharacterproxy.cpp:436
namespace f4m_141a6e3b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpCharacterProxyInternals_QueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m70->vf5();
}
}   // namespace f4m_141a6e3b0

// @f4 0x141a6e3c0
// hknpCharacterProxyInternals::QueryCollector::getHits   hknpcharacterproxy.cpp:441
namespace f4m_141a6e3d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpCharacterProxyInternals_QueryCollector_getHits(Object* apArg1)
{
    apArg1->m70->vf6();
}
}   // namespace f4m_141a6e3d0

// @f4 0x141a6e3e0
// hknpCharacterProxyInternals::QueryCollector::reset   hknpcharacterproxy.cpp:446
namespace f4m_141a6e3f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x44];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpCharacterProxyInternals_QueryCollector_reset(Object* apArg1)
{
    apArg1->m70->vf2();
    apArg1->m28 = 0;
}
}   // namespace f4m_141a6e3f0

// @f4 0x141a6eb90
// hknpCharacterProxyInternals::removePhantom   hknpcharacterproxy.cpp:935
namespace f4m_141a6eba0 {
extern "C" void hknpWorld_destroyBodies(void* self, void* lock, uint32_t count, uint32_t flag);

struct FUN_141a6eba0_Struct {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
};

extern "C" void hknpCharacterProxyInternals_removePhantom(FUN_141a6eba0_Struct* self)
{
    if (self->unk30 != 0x7FFFFFFF) {
        void* p = self->unk38;
        if (p != nullptr) {
            hknpWorld_destroyBodies(p, &self->unk30, 1, 1);
        }
        self->unk30 = 0x7FFFFFFF;
    }
}
}   // namespace f4m_141a6eba0

// @f4 0x141a6ebd0
// hknpCharacterProxyInternals::updatePhantom   hknpcharacterproxy.cpp:949
namespace f4m_141a6ebe0 {
// The handle of a body in a Havok world.
struct hknpBodyId {
    bool isValid() const { return serialAndIndex != 0x7fffffff; }

    uint32_t serialAndIndex;
};

class hkTransformf {
public:
    float data[16];
};

struct hknpActivationBehavior {
    enum Enum { ZERO, ACTIVATE, ALL };
};

class hknpWorld {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
};

class hknpCharacterProxy {
public:
    uint8_t unk00[0x30];
    hknpBodyId bodyId;          // 0x30
    uint32_t unk34;
    hknpWorld* world;           // 0x38
    hkTransformf transform;     // 0x40
    uint8_t unk80[304 - 0x80];
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void updatePhantom();
};

// Moves the phantom body to the proxy's transform when the proxy has one.
// src: PC_PDB_2019 0x141a6ebe0
void hknpCharacterProxyInternals::updatePhantom()
{
    if (bodyId.isValid())
        world->setBodyTransform(bodyId, transform, hknpActivationBehavior::ACTIVATE);
}
}   // namespace f4m_141a6ebe0

// @f4 0x141a6ec00
// hknpCharacterProxyInternals::updateOverlappingTriggers   hknpcharacterproxy.cpp:349
namespace f4m_141a6ec10 {

// src: PC_PDB_2019 0x141a6ec10 hknpCharacterProxyInternals::updateOverlappingTriggers

struct hknpBodyId { hkUint32 m_serialAndIndex; };  // src: reasoned

class hknpTriggerEvent {
public:
    enum Status { STATUS_ENTERED = 0, STATUS_EXITED = 1 };  // src: reasoned
};

class hknpCharacterProxy {
public:
    struct TriggerShape {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkBool m_seen;  // src: reasoned
        bool operator==(const TriggerShape& o) const
        {
            return m_bodyId.m_serialAndIndex == o.m_bodyId.m_serialAndIndex && m_shapeKey == o.m_shapeKey;
        }
    };
    char pad0[0x110];
    hkArray<TriggerShape, hkContainerHeapAllocator> m_overlappingTriggers;  // +0x110 src: reasoned
    char pad120[0x130 - 0x120];
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void fireTriggerVolumeInteraction(hknpBodyId bodyId, hkUint32 shapeKey, hknpTriggerEvent::Status status) const;
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

void hknpCharacterProxyInternals::updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < m_overlappingTriggers.getSize(); i++)
        m_overlappingTriggers[i].m_seen = false;

    for (int i = 0; i < triggersSeen.getSize(); i++) {
        const TriggerShape& t = triggersSeen[i];
        int idx = m_overlappingTriggers.indexOf(t);
        if (idx == -1) {
            if (t.m_seen) {
                fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
                m_overlappingTriggers.pushBack(t);
                continue;
            }
            fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
        } else if (t.m_seen) {
            m_overlappingTriggers[idx].m_seen = true;
            continue;
        } else {
            m_overlappingTriggers.removeAt(idx);
        }
        fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
    }

    for (int i = m_overlappingTriggers.getSize() - 1; i >= 0; i--) {
        const TriggerShape& ts = m_overlappingTriggers[i];
        if (!ts.m_seen) {
            fireTriggerVolumeInteraction(ts.m_bodyId, ts.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
            m_overlappingTriggers.removeAt(i);
        }
    }
}
}   // namespace f4m_141a6ec10

// @f4 0x141a6ee40
// hknpCharacterProxyInternals::updateTriggersSeen   hknpcharacterproxy.cpp:312
namespace f4m_141a6ee50 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct TriggerArrayAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hknpCharacterProxy
{
    struct TriggerShape
    {
        int m_bodyId;
        int m_shapeKey;
        hkBool m_seenThisStep;

        bool operator==(const TriggerShape& o) const { return m_bodyId == o.m_bodyId && m_shapeKey == o.m_shapeKey; }
    };
};

template <typename T>
class hkLocalArray : public hkArray<T, TriggerArrayAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
};

struct hknpCharacterProxyInternals
{
    struct TriggerHit
    {
        hknpCharacterProxy::TriggerShape m_trigger;
        float m_fraction;
    };

    class QueryCollector : public hknpCollisionQueryCollector
    {
    public:
        hkArray<TriggerHit, TriggerArrayAllocator> m_triggerHits;
    };

    static void updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

// src: PC_PDB_2019 0x141a6ee50
void hknpCharacterProxyInternals::updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < triggersSeen.getSize(); i++) {
        triggersSeen[i].m_seenThisStep = false;
    }

    for (int i = 0; i < collector->m_triggerHits.getSize(); i++) {
        const TriggerHit& hit = collector->m_triggerHits[i];
        if (hit.m_fraction <= maxFraction) {
            int index = triggersSeen.indexOf(hit.m_trigger);
            if (index != -1) {
                triggersSeen[index].m_seenThisStep = true;
            } else {
                triggersSeen.pushBack(hit.m_trigger);
            }
        }
    }
}
}   // namespace f4m_141a6ee50

// @f4 0x141a6f160
// hknpBodyManager::getProperty<hknpCharacterProxyProperty>   hknpbodymanager.inl:276
namespace f4m_141a6f170 {
struct hknpBodyId
{
	unsigned int m_value;
};

struct HkArrayBase
{
	unsigned int* m_data;
	int m_size;
	int m_capacity;
};

struct HkBitFieldStorage
{
	HkArrayBase m_words;
	unsigned int m_numBits;
};

struct HkBitField
{
	HkBitFieldStorage m_storage;
};

struct PropertyBuffer
{
	int m_bufferSize;
	int m_propertySize;
	HkBitField m_occupancy;
	void* m_properties;
};

PropertyBuffer* hkMapBase_getWithDefault(void* map, unsigned __int16 key, void* defaultValue);

// hknpBodyManager::getProperty<hknpCharacterProxyProperty>  // src: PDB 1.10.155
void* hknpBodyManager_getProperty(void* manager, hknpBodyId bodyId, unsigned __int16 key)
{
	PropertyBuffer* buffer = hkMapBase_getWithDefault((char*)manager + 0x48, key, nullptr);
	if (buffer != nullptr
		&& buffer->m_occupancy.m_storage.m_numBits > bodyId.m_value
		&& ((buffer->m_occupancy.m_storage.m_words.m_data[((long long)(int)bodyId.m_value) >> 5] >> (bodyId.m_value & 0x1F)) & 1u) != 0)
	{
		return (char*)buffer->m_properties + (unsigned __int64)bodyId.m_value * 8;
	}
	return nullptr;
}
}   // namespace f4m_141a6f170

// @f4 0x141a6f1e0
// hkAllocateStack<hknpCharacterProxy::TriggerShape>   hkmemoryrouter.h:372
namespace f4m_141a6f1f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint32_t d[3]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141a6f1f0

// @f4 0x141a6f230
// hkAllocateStack<hkSurfaceConstraintInfo>   hkmemoryrouter.h:372
namespace f4m_141a6f240 {
struct ScratchArena
{
    void* allocator;
    char* allocation;
    int32_t maximumRequest;
    char* cursor;
    char* end;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_2(int32_t count)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * 64 + 127) & ~127;
    char* start = arena->cursor;
    char* next = start + bytes;
    if (bytes <= arena->maximumRequest && next <= arena->end)
    {
        arena->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
}
}   // namespace f4m_141a6f240

// @f4 0x141a6f280
// hkAllocateStack<hkSurfaceConstraintInteraction>   hkmemoryrouter.h:372
namespace f4m_141a6f290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_3(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141a6f290

// @f4 0x141a6f2d0
// hkDeallocateStack<hknpCharacterProxy::TriggerShape>   hkmemoryrouter.h:385
namespace f4m_141a6f2e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa6f2e0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeapa6f2e0* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 12-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_f(void* a_block, int a_count)
{
	int size = (a_count * 12 + 0x7f) & ~0x7f;
	ScrapHeapa6f2e0* heap = static_cast<ScrapHeapa6f2e0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, a_block, aligned);
}
}   // namespace f4m_141a6f2e0

// @f4 0x141a6f340
// hkDeallocateStack<hkSurfaceConstraintInfo>   hkmemoryrouter.h:385
namespace f4m_141a6f350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkSurfaceConstraintInfo {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkSurfaceConstraintInfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141a6f350

// @f4 0x141a6f3b0
// hkDeallocateStack<hkSurfaceConstraintInteraction>   hkmemoryrouter.h:385
namespace f4m_141a6f3c0 {
// src: reasoned name for the per-thread allocator state.
struct ThreadLocalStackAllocator
{
    const void* vtable;
    void* implementation;
    int slabSize;
    char* cursor;
    char* slabEnd;
    char* deferredFreeEnd;
};

extern "C" DWORD hkMemoryRouter_s_memoryRouter;
void hkLifoAllocator_slowBlockFree(ThreadLocalStackAllocator* allocator, void* block, int size);

// src: reasoned name from the size rounding and cursor rewind.
void ReleaseThreadLocalBlocks(char* block, int count)
{
    int size = (count * 16 + 127) & ~127;
    ThreadLocalStackAllocator* allocator =
        static_cast<ThreadLocalStackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && block + alignedSize == allocator->cursor &&
        allocator->deferredFreeEnd != block)
    {
        allocator->cursor = block;
        return;
    }
    hkLifoAllocator_slowBlockFree(allocator, block, alignedSize);
}
}   // namespace f4m_141a6f3c0

// @f4 0x141a6f430
// hknpWorld::setBodyProperty<hknpCharacterProxyProperty>   hknpworld.inl:431
namespace f4m_141a6f440 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_141a6f440

// @f4 0x141a6f4a0
// hknpBodyManager::setProperty<hknpCharacterProxyProperty>   hknpbodymanager.inl:244
namespace f4m_141a6f4b0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x141a6f4b0
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hknpCharacterProxyProperty>(hknpBodyId id, hkUint16 key, const hknpCharacterProxyProperty& value);
}   // namespace f4m_141a6f4b0

// @f4 0x141a6f580
// hkSignal1<hknpWorld *>::subscribe<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>   hksignalslots.hxx:97
namespace f4m_141a6f590 {
// hkSignal1_subscribe: subscribes a member function of a hknpCharacterProxy to a Havok one-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal1_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterProxy;

typedef hkSignal1<hknpWorld*> SignalType;
typedef void (hknpCharacterProxy::*SlotMethod)(hknpWorld*);

template SignalType::Slot* SignalType::hkSignal1_subscribe<hknpCharacterProxy, SlotMethod>(hknpCharacterProxy* object, SlotMethod method, const char* name);
}   // namespace f4m_141a6f590

// @f4 0x141a6f800
// hkLocalArray<hknpCharacterProxy::TriggerShape>::hkLocalArray<hknpCharacterProxy::TriggerShape>   hklocalarray.h:35
namespace f4m_141a6f810 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct TriggerShape {
        uint8_t data[0xC];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpCharacterProxy::TriggerShape>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterProxy::TriggerShape>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f810

// @f4 0x141a6f890
// hkLocalArray<hkSurfaceConstraintInfo>::hkLocalArray<hkSurfaceConstraintInfo>   hklocalarray.h:35
namespace f4m_141a6f8a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f8a0

// @f4 0x141a6f910
// hkLocalArray<hkSurfaceConstraintInteraction>::hkLocalArray<hkSurfaceConstraintInteraction>   hklocalarray.h:35
namespace f4m_141a6f920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkSurfaceConstraintInteraction {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInteraction>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInteraction>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f920

// @f4 0x141a6fa40
// hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fa50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fa50

// @f4 0x141a6faa0
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fab0 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// A character-proxy contact record; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct CharacterProxyContact
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct CharacterProxyContactArray
{
	CharacterProxyContact* m_data;   // 0x00
	int m_size;                      // 0x08
	int m_capacityAndFlags;          // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Destroys the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hknpCharacterProxy::Contact,
// hkContainerHeapAllocator>::~hkArray
void hkArray_dtor_2(CharacterProxyContactArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141a6fab0

// @f4 0x141a6fb00
// hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fb10 {
struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct HavokArray
{
    void* elements;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_3();
};

void HavokArray::hkArray_dtor_3()
{
    const int32_t elementSize = 16;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(elements, (capacity & 0x3fffffff) * elementSize);
    }
    elements = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fb10

// @f4 0x141a6fb60
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fb70 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a6fb70

// @f4 0x141a6fbc0
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::~hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fbd0 {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

// An array whose backing block is released in units of 64-byte items.  src: layout read from the call site.
struct Target {
    void* data;          // +0x00
    uint32_t size;       // +0x08
    int32_t capacity;    // +0x0c, high bit set means the block is not owned
};

void hkArray_dtor_5(Target* self) {
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->data, (cap & 0x3fffffff) * 64);
    }
    self->data = nullptr;
    self->capacity = 0x80000000;
}
}   // namespace f4m_141a6fbd0

// @f4 0x141a6fc20
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::~hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fc30 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fc30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a6fc30 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fc30 {
    Item141a6fc30* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_6();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fc30::hkArray_dtor_6()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fc30*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fc30)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fc30

// @f4 0x141a6fce0
// hkInplaceArray<hknpCharacterProxyInternals::TriggerHit,4,hkContainerHeapAllocator>::~hkInplaceArray<hknpCharacterProxyInternals::TriggerHit,4,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141a6fcf0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fcf0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a6fcf0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fcf0 {
    Item141a6fcf0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkInplaceArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fcf0::hkInplaceArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fcf0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fcf0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fcf0

// @f4 0x141a6fd40
// hkLocalArray<hknpCharacterProxy::TriggerShape>::~hkLocalArray<hknpCharacterProxy::TriggerShape>   hklocalarray.h:54
namespace f4m_141a6fd50 {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack141a6fd50(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element141a6fd50
{
    char data[0xc];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray141a6fd50
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray141a6fd50() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray141a6fd50 : public hkArray141a6fd50<T>
{
public:
    ~hkLocalArray141a6fd50()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack141a6fd50(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray141a6fd50<Element141a6fd50>;
}   // namespace f4m_141a6fd50

// @f4 0x141a6ff80
// hknpCharacterProxyInternals::QueryCollector::~QueryCollector
namespace f4m_141a6ff90 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];


struct PairBuffer {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

void hknpCharacterProxyInternals_QueryCollector_dtor(PairBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141a6ff90

// @f4 0x141a6ffe0
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>::operator new   hksignalslots.hxx:51
namespace f4m_141a6fff0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a6fff0

// @f4 0x141a70020
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>::operator delete   hksignalslots.hxx:51
namespace f4m_141a70030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141a70030

// @f4 0x141a70060
// hknpCharacterProxyInternals::QueryCollector::operator delete   hknpcharacterproxyinternals.h:47
namespace f4m_141a70070 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCharacterProxyInternals_QueryCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace f4m_141a70070

// @f4 0x141a700a0
// hknpCharacterProxy::operator delete   hknpcharacterproxy.h:109
namespace f4m_141a700b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCharacterProxy_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141a700b0

// @f4 0x141a701a0
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>::`scalar deleting destructor'
namespace f4m_141a701b0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterProxy; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterProxy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141a701b0

// @f4 0x141a70270
// hknpCharacterProxy::`scalar deleting destructor'
namespace f4m_141a70280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterProxy_dtor(void* self);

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

hkObj* target_141a70280(hkObj* self, uint32_t flags) {
    hknpCharacterProxy_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a70280

// @f4 0x141a702d0
// hkArrayBase<hknpCharacterProxyListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a702e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a702e0

// @f4 0x141a70330
// hkArrayBase<hknpCharacterProxy::Contact>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70340 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70340

// @f4 0x141a70390
// hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a703a0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a703a0

// @f4 0x141a703f0
// hkArrayBase<hknpCharacterProxy::TriggerShape>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70400 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141a70400

// @f4 0x141a70440
// hkArrayBase<hkSurfaceConstraintInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70450 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70450

// @f4 0x141a704a0
// hkArrayBase<hkSurfaceConstraintInteraction>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a704b0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_6(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_6(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a704b0

// @f4 0x141a70500
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne   hkarray.inl:361
namespace f4m_141a70510 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct ObjectInteraction {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hknpCharacterProxy::ObjectInteraction& hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(hknpCharacterProxy::ObjectInteraction));
    }
    return m_data[m_size++];
}
}   // namespace f4m_141a70510

// @f4 0x141a70550
// hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::_expandOne   hkarray.inl:361
namespace f4m_141a70560 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141a70560

// @f4 0x141a705a0
// hkArrayBase<hknpCharacterProxy::Contact>::_pushBack   hkarray.inl:274
namespace f4m_141a705b0 {
struct Transform
{
    __m128 rotationX;
    __m128 rotationY;
    __m128 rotationZ;
    __m128 translation;
};

struct TransformArray
{
    Transform* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct ArrayAllocator;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, uint32_t entrySize);

void hkArrayBase_pushBack(TransformArray* array, ArrayAllocator* allocator, const Transform& value)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Transform));
    new (array->entries + array->size) Transform(value);
    ++array->size;
}
}   // namespace f4m_141a705b0

// @f4 0x141a70610
// hkArrayBase<hknpCharacterProxy::TriggerShape>::_pushBack   hkarray.inl:274
namespace f4m_141a70620 {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { float t,a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace f4m_141a70620

// @f4 0x141a70680
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_reserve   hkarray.inl:76
namespace f4m_141a70690 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70690

// @f4 0x141a706d0
// hkArrayBase<hkSurfaceConstraintInfo>::_reserve   hkarray.inl:76
namespace f4m_141a706e0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a706e0

// @f4 0x141a70720
// hkArrayBase<hkSurfaceConstraintInteraction>::_reserve   hkarray.inl:76
namespace f4m_141a70730 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70730

// @f4 0x141a70770
// hkArrayBase<hkSurfaceConstraintInfo>::_setSize   hkarray.inl:310
namespace f4m_141a70780 {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141a70780
{
    char data[0x40];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141a70780
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141a70780<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141a70780<Element141a70780>;
}   // namespace f4m_141a70780

// @f4 0x141a707d0
// hkArrayBase<hkSurfaceConstraintInteraction>::_setSize   hkarray.inl:310
namespace f4m_141a707e0 {
// Stand-in for the array this method grows: inline data pointer, element count,
// and a packed capacity word whose low 30 bits hold the real capacity.
struct StageArray {
    void* data;
    int size;
    int capacityFlags;
};

// Grows the backing store of an array to at least minCount elements and writes
// the outcome to *result.  src: call site
extern "C" void* hkArrayUtil_reserve(bool* result, void* allocator, StageArray* array,
                               int minCount, int itemSize);

void hkArrayBase_setSize(StageArray* array, void* allocator, int count)
{
    int capacity = array->capacityFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = capacity + capacity;
        int newCapacity = count < doubled ? doubled : count;
        bool result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, 2 * sizeof(void*));
        array->size = count;
    } else {
        array->size = count;
    }
}
}   // namespace f4m_141a707e0

// @f4 0x141a70850
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>::call   hksignalslots.hxx:58
namespace f4m_141a70860 {
struct Object_141a70860
{
    void hkSignal1_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a70860::hkSignal1_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_141a70860

// @f4 0x141a70860
// hkArrayBase<hknpCharacterProxyListener *>::clear   hkarray.inl:90
namespace f4m_141a70870 {
// hkArrayBase_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70870 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear();
};

void Object_141a70870::hkArrayBase_clear()
{
    value = 0;
}
}   // namespace f4m_141a70870

// @f4 0x141a70870
// hkArrayBase<hknpCharacterProxy::Contact>::clear   hkarray.inl:90
namespace f4m_141a70880 {
// hkArrayBase_clear_2: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70880 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_2();
};

void Object_141a70880::hkArrayBase_clear_2()
{
    value = 0;
}
}   // namespace f4m_141a70880

// @f4 0x141a70880
// hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::clear   hkarray.inl:90
namespace f4m_141a70890 {
// hkArrayBase_clear_3: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70890 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_3();
};

void Object_141a70890::hkArrayBase_clear_3()
{
    value = 0;
}
}   // namespace f4m_141a70890

// @f4 0x141a70890
// hkArrayBase<hknpCharacterProxy::TriggerShape>::clear   hkarray.inl:90
namespace f4m_141a708a0 {
// hkArrayBase_clear_4: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708a0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_4();
};

void Object_141a708a0::hkArrayBase_clear_4()
{
    value = 0;
}
}   // namespace f4m_141a708a0

// @f4 0x141a708a0
// hkArrayBase<hkSurfaceConstraintInfo>::clear   hkarray.inl:90
namespace f4m_141a708b0 {
// hkArrayBase_clear_5: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708b0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_5();
};

void Object_141a708b0::hkArrayBase_clear_5()
{
    value = 0;
}
}   // namespace f4m_141a708b0

// @f4 0x141a708b0
// hkArrayBase<hkSurfaceConstraintInteraction>::clear   hkarray.inl:90
namespace f4m_141a708c0 {
// hkArrayBase_clear_6: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708c0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_6();
};

void Object_141a708c0::hkArrayBase_clear_6()
{
    value = 0;
}
}   // namespace f4m_141a708c0

// @f4 0x141a708c0
// hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a708d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a708d0

// @f4 0x141a70920
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70930 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70930

// @f4 0x141a70980
// hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70990 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a70990 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a70990 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a70990 {
    Item141a70990* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_3();
};

// hkArray::clearAndDeallocate.
void HavokArray141a70990::hkArray_clearAndDeallocate_3()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a70990*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a70990)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a70990

// @f4 0x141a709e0
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a709f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a709f0

// @f4 0x141a70a40
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70a50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_5(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70a50

// @f4 0x141a70aa0
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70ab0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_6(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70ab0

// @f4 0x141a70b00
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a70b10 {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct TransformRows
{
    Vector4 rows[3];
};

struct TransformArray
{
    TransformRows* entries;
    int32_t count;
    uint32_t capacityAndFlags;

    TransformRows* hkArray_expandOne();
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, int32_t elementSize);

TransformRows* TransformArray::hkArray_expandOne()
{
    if (count == static_cast<int32_t>(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(TransformRows));

    TransformRows* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace f4m_141a70b10

// @f4 0x141a70b50
// hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a70b60 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_2(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141a70b60

// @f4 0x141a70ce0
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy,void (__cdecl hknpCharacterProxy::*)(hknpWorld *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141a70cf0 {
// hkSignal1<hknpWorld*>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld*)>::matchMethod
// src: PDB 1.10.155
// src: reasoned (hkSlot / Slot member layout: hkSignalSlots.h)

struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    hkSlot* m_next;   // +0x08
    void* m_object;   // +0x10
};

struct hkMemberSlot : hkSlot
{
    // A pointer to a member function of hknpCharacterProxy, stored as a plain code pointer.
    void* m_method;   // +0x18
};

int hkSignal1_MemberSlot_matchMethod(const hkMemberSlot* self, const void* methodData, int methodLength)
{
    return methodLength == sizeof(void*) && *(const void**)methodData == self->m_method;
}
}   // namespace f4m_141a70cf0

// @f4 0x141a70d00
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a70d10 {
// hkArray_pushBack: appends a 4x4 matrix to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Matrix44
{
    __m128 rows[4];
};

struct MatrixArray
{
    void hkArray_pushBack(const Matrix44& a_value);

    Matrix44* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, MatrixArray* a_array, unsigned int a_elementSize);

void MatrixArray::hkArray_pushBack(const Matrix44& a_value)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x40);
    }
    new (data + size) Matrix44(a_value);
    ++size;
}
}   // namespace f4m_141a70d10

// @f4 0x141a70d70
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a70d80 {
// One 12-byte stored element.  src: reasoned name
struct Element
{
    uint32_t a;   // +0x00
    uint32_t b;   // +0x04
    uint32_t c;   // +0x08
};

// The array: data, element count and the packed capacity-and-flags word.
// src: reasoned name
struct Array
{
    Element* data;             // +0x00
    int32_t  count;            // +0x08
    int32_t  capacityAndFlags; // +0x0c
};

// Grows the array to hold one more element.  src: reasoned name
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t elementSize);

// The array allocator singleton.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Appends one element to the array.  src: reasoned name
void hkArray_pushBack_2(Array* self, const Element* value)
{
    if (self->count == (self->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 0xc);

    Element* element = &self->data[self->count];
    if (element != NULL)
    {
        element->a = value->a;
        element->b = value->b;
        element->c = value->c;
    }
    ++self->count;
}
}   // namespace f4m_141a70d80

// @f4 0x141a70e30
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a70e40 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70e40

// @f4 0x141a70f00
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a70f10 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkSurfaceConstraintInfo));
    }
    m_size = n;
}
}   // namespace f4m_141a70f10

// @f4 0x141a70f60
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a70f70 {
// src: PDB 1.10.155
struct hkArrayBase_hkSurfaceConstraintInteraction {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

// src: PDB 1.10.155
struct hkResult {
    uint32_t code;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void hkArray_setSize(hkArrayBase_hkSurfaceConstraintInteraction* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, &thisPtr->m_data, newCapacity, 16);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace f4m_141a70f70
