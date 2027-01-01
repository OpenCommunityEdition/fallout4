#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aaa040
// hkDisplaySemiCircle::hkDisplaySemiCircle   hkdisplaysemicircle.cpp:35
namespace f4m_141aaa050 {
// src: PC_PDB_2019 0x141aaa050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e06610[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplaySemiCircle
{
public:
    hkDisplaySemiCircle();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_normal;   // 70 hkVector4f
    struct { __m128 unk00; } m_perp;   // 80 hkVector4f
    struct { __m128 unk00; } m_center;   // 90 hkVector4f
    float m_thetaMin;   // A0
    float m_thetaMax;   // A4
    float m_radius;   // A8
    int m_numSegments;   // AC
};

hkDisplaySemiCircle::hkDisplaySemiCircle()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x5;
    unk10 = 0;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_normal.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e06610;
    m_thetaMin = 0.0f;
    m_thetaMax = 0.0f;
    m_radius = 0.0f;
    m_numSegments = 0;
    m_center.unk00 = _mm_setzero_ps();
    m_perp.unk00 = _mm_setzero_ps();
}
}   // namespace f4m_141aaa050

// @f4 0x141aaa0c0
// hkDisplaySemiCircle::buildGeometry   hkdisplaysemicircle.cpp:75
namespace f4m_141aaa0d0 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x78];
};

struct hkDisplaySemiCircle : public hkDisplayGeometry {
    hkVector4f m_center;
    int pad_a0[3];
    int m_numSegments;

protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& points);
public:
    void buildGeometry();
};

void hkDisplaySemiCircle::buildGeometry() {
    m_geometry = new hkGeometry();
    generatePoints(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_center);

    int centerIdx = m_geometry->m_vertices.getSize() - 1;
    m_geometry->m_triangles.setSize(m_numSegments);

    for (int i = 0; i < m_numSegments; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = centerIdx;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }
}
}   // namespace f4m_141aaa0d0

// @f4 0x141aaa3a0
// hkDisplaySemiCircle::getNormal   hkdisplaysemicircle.cpp:127
namespace f4m_141aaa3b0 {
// src: PC_PDB_2019 0x141aaa3b0
//
// Returns the semi-circle's normal vector.

class hkVector4f {
public:
    __m128 m_quad;   // +0x00
};

class hkDisplaySemiCircle {
public:
    unsigned char pad_0000[0x70];
    hkVector4f m_normal;   // +0x70

    hkVector4f getNormal() const;
};

hkVector4f hkDisplaySemiCircle::getNormal() const
{
    return m_normal;
}
}   // namespace f4m_141aaa3b0

// @f4 0x141aaa3c0
// hkDisplaySemiCircle::getCenter   hkdisplaysemicircle.cpp:158
namespace f4m_141aaa3d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 values;
};

class hkDisplaySemiCircle
{
    uint8_t unknown000[0x70];
    uint8_t unknown070[0x20];
    hkVector4f center;
    uint8_t unknown0a0[0x10];
public:
    hkVector4f hkDisplaySemiCircle_getCenter();
};

hkVector4f hkDisplaySemiCircle::hkDisplaySemiCircle_getCenter()
{
    return center;
}
}   // namespace f4m_141aaa3d0

// @f4 0x141aaa3e0
// hkDisplaySemiCircle::getPerp   hkdisplaysemicircle.cpp:132
namespace f4m_141aaa3f0 {
// A 16-byte vector, 16-byte aligned like the engine's SSE values.
struct Vec16
{
    __m128 Value;
};

// An object that keeps a vector in its tail.
class VecHolder
{
public:
    Vec16* hkDisplaySemiCircle_getPerp(Vec16* out);

private:
    unsigned char Header[0x80];     // 0x00
    Vec16 Value;                    // 0x80
};

// src: PC_PDB_2019 0x141aaa3f0
Vec16* VecHolder::hkDisplaySemiCircle_getPerp(Vec16* out)
{
    *out = Value;
    return out;
}
}   // namespace f4m_141aaa3f0

// @f4 0x141aaa400
// hkDisplaySemiCircle::getThetaMin   hkdisplaysemicircle.cpp:137
namespace f4m_141aaa410 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    float ma0; // +0xa0
};


float hkDisplaySemiCircle_getThetaMin(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace f4m_141aaa410

// @f4 0x141aaa410
// hkDisplaySemiCircle::getThetaMax   hkdisplaysemicircle.cpp:142
namespace f4m_141aaa420 {
struct Object;

struct Object
{
    uint8_t pad0[0xa4];
    float ma4; // +0xa4
};


float hkDisplaySemiCircle_getThetaMax(Object* apArg1)
{
    return apArg1->ma4;
}
}   // namespace f4m_141aaa420

// @f4 0x141aaa420
// hkDisplaySemiCircle::getRadius   hkdisplaysemicircle.cpp:147
namespace f4m_141aaa430 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkDisplaySemiCircle_getRadius(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141aaa430

// @f4 0x141aaa430
// hkDisplaySemiCircle::getNumSegments   hkdisplaysemicircle.cpp:152
namespace f4m_141aaa440 {
struct Record_141aaa440
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned int unka8;
    int value;
};
int hkDisplaySemiCircle_getNumSegments(const Record_141aaa440* record)
{
    return record->value;
}
}   // namespace f4m_141aaa440

// @f4 0x141aaa5c0
// hkDisplaySemiCircle::operator delete   hkdisplaysemicircle.h:16
namespace f4m_141aaa5d0 {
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

void hkDisplaySemiCircle_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aaa5d0

// @f4 0x141aaa610
// hkDisplaySemiCircle::`scalar deleting destructor'
namespace f4m_141aaa620 {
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

hkObj* target_141aaa620(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aaa620
