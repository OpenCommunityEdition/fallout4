#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141928e50
// hkDisplayCapsule::hkDisplayCapsule   hkdisplaycapsule.cpp:16
namespace f4m_141928e60 {
struct hkDisplayCapsule;
struct Object2;
struct Object3;

struct hkDisplayCapsule
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m60; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern unsigned char DAT_142dd50d8[];
extern unsigned char DAT_142dd5258[];

hkDisplayCapsule* hkDisplayCapsule_ctor(hkDisplayCapsule* apThis, Object2* top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m8 = 0xffff0001;
    apThis->m10 = 0;
    apThis->m60 = 8;
    (&apThis->m0)[0] = DAT_142dd50d8;
    apThis->m20 = DAT_143828620;
    apThis->m30 = DAT_143828630;
    apThis->m40 = DAT_143828640;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = DAT_142dd5258;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top->m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace f4m_141928e60

// @f4 0x141928ee0
// hkDisplayCapsule::buildGeometry   hkdisplaycapsule.cpp:23
namespace f4m_141928ef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* __restrict m58;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* __restrict m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    unsigned int m1c;
    void* __restrict m20;
    int m28;
    int m2c;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x58];
    uint8_t m70;
    uint8_t pad71[0xf];
    uint8_t m80;
    uint8_t pad81[0xf];
    float m90;
    int m98;
    int m94;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c68178[];
extern unsigned char DAT_143828620[];
void hkGeometryUtils_createCapsuleGeometry(void*, void*, float, int, int, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayCapsule_buildGeometry(Object4* apArg1)
{
    Object3* __restrict value3;
    Object3* __restrict result2 = (Object3*)((Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->m58->vf1(0x30);
    if (0 != result2) {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142c68178;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    } else {
        value3 = 0;
    }
    int value4 = apArg1->m98;
    float value5 = apArg1->m90;
    apArg1->m10 = value3;
    hkGeometryUtils_createCapsuleGeometry(&apArg1->m70, &apArg1->m80, value5, (apArg1->m94), value4, (DAT_143828620), value3);
}
}   // namespace f4m_141928ef0

// @f4 0x141929200
// hkDisplayCapsule::operator delete   hkdisplaycapsule.h:17
namespace f4m_141929210 {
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

void hkDisplayCapsule_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141929210

// @f4 0x141929250
// hkDisplayCapsule::`scalar deleting destructor'
namespace f4m_141929260 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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

hkObj* target_141929260(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141929260
