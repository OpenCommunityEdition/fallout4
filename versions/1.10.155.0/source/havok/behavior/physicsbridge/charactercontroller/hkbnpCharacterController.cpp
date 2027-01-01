#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a6b730
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141a6b740 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141a6b740

// @f4 0x141a6b750
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141a6b760 {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141a6b760

// @f4 0x141a6b780
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_141a6b790 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_141a6b790

// @f4 0x141a6b7a0
// hkMath::isFinite   hkmathfuncs.h:871
namespace f4m_141a6b7b0 {
bool hkMath_isFinite(float value)
{
    unsigned int bits;
    unsigned int* p = (unsigned int*)&value;
    bits = *p;
    return (bits & 0x7f800000) != 0x7f800000;
}
}   // namespace f4m_141a6b7b0

// @f4 0x141a6b7c0
// hkbnpCharacterController::hkbnpCharacterController   hkbnpcharactercontroller.cpp:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a6b7d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141a6b7d0 (symbol map: hkbnpCharacterController::hkbnpCharacterController(hkbnpPhysicsInterface const&);
//      m_surfaceInfo at +0x20 is the hknpCharacterSurfaceInfo passed to hknpCharacterProxy::checkSupportWithCollector)

class hkbnpPhysicsInterface;

struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hknpCharacterSurfaceInfo()
        : m_isSurfaceDynamic(false)
        , m_supportedState(SUPPORTED)
        , m_surfaceDistanceExcess(0.0f)
    {
        m_surfaceNormal = hkVector4::getConstant<HK_QUADREAL_0010>();
        m_surfaceVelocity.setZero();
    }

    hkBool m_isSurfaceDynamic;                          // 00
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 01
    hkReal m_surfaceDistanceExcess;                     // 04
    hkVector4 m_surfaceNormal;                          // 10
    hkVector4 m_surfaceVelocity;                        // 20
};

class hkbCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbCharacterController() {}
};

class hkbnpCharacterController : public hkbCharacterController
{
public:
    hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface);
    virtual ~hkbnpCharacterController();

protected:
    const hkbnpPhysicsInterface* m_physicsInterface;   // 10
    hknpCharacterSurfaceInfo m_surfaceInfo;            // 20
};

hkbnpCharacterController::hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface)
    : m_physicsInterface(&physicsInterface)
{
    m_surfaceInfo.m_surfaceNormal.setAll(5.0f);
}
}   // namespace f4m_141a6b7d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a6b800
// hkbnpCharacterController::~hkbnpCharacterController   hkbnpcharactercontroller.cpp:33
namespace f4m_141a6b810 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbnpCharacterController_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a6b810

// @f4 0x141a6bcb0
// hkbnpCharacterController::setCollisionFilterInfo   hkbnpcharactercontroller.cpp:184
namespace f4m_141a6bcc0 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hknpWorld_setBodyCollisionFilterInfo(uint64_t, uint32_t, uint32_t, uint64_t);

void hkbnpCharacterController_setCollisionFilterInfo(int64_t *argument1,uint32_t argument2)
{
  uint64_t value1;
  uint32_t buffer8 [2];

  ((Callback2V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(buffer8));
  value1 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x60)))((uint64_t)(argument1));
  hknpWorld_setBodyCollisionFilterInfo((uint64_t)(value1), (uint32_t)(buffer8[0]), (uint32_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a6bcc0

// @f4 0x141a6be80
// hkbCharacterController::operator delete   hkbcharactercontroller.h:20
namespace f4m_141a6be90 {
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

void hkbCharacterController_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a6be90

// @f4 0x141a6bed0
// hkbnpCharacterController::operator delete   hkbnpcharactercontroller.h:25
namespace f4m_141a6bee0 {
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

void hkbnpCharacterController_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a6bee0

// @f4 0x141a6bf50
// hkbCharacterController::`scalar deleting destructor'
namespace f4m_141a6bf60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141a6bf60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a6bf60

// @f4 0x141a6bfb0
// hkbnpCharacterController::`scalar deleting destructor'
namespace f4m_141a6bfc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpCharacterController_dtor(void* self);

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

hkObj* target_141a6bfc0(hkObj* self, uint32_t flags) {
    hkbnpCharacterController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a6bfc0
