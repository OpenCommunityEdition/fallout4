#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141aabef0
// hkDisplayTaperedCapsule::hkDisplayTaperedCapsule   hkdisplaytaperedcapsule.cpp:16
namespace f4m_141aabf00 {
// src: PC_PDB_2019 0x141aabf00
class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void setZero() { m_quad = _mm_setzero_ps(); }
};

extern hkVector4f DAT_143828620; // (1,0,0,0)
extern hkVector4f DAT_143828630; // (0,1,0,0)
extern hkVector4f DAT_143828640; // (0,0,1,0)

class hkRotationf
{
public:
    hkVector4f m_col0, m_col1, m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    void setIdentity()
    {
        m_rotation.m_col0 = DAT_143828620;
        m_rotation.m_col1 = DAT_143828630;
        m_rotation.m_col2 = DAT_143828640;
        m_translation.setZero();
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_header = 0xFFFF0001; }
    unsigned int m_header; // m_memSizeAndFlags / m_referenceCount
};

class hkGeometry;
enum hkDisplayGeometryType { HK_DISPLAY_TAPERED_CAPSULE = 10 };

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry(hkDisplayGeometryType type) : m_geometry(0), m_type(type) { m_transform.setIdentity(); }
    virtual ~hkDisplayGeometry();
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};

class hkDisplayTaperedCapsule : public hkDisplayGeometry
{
public:
    hkDisplayTaperedCapsule(const hkVector4f& top, const hkVector4f& bottom, float topRadius, float bottomRadius, int numSides, int numHeightSegments);
    virtual ~hkDisplayTaperedCapsule();
    hkVector4f m_top;
    hkVector4f m_bottom;
    float m_topRadius;
    float m_bottomRadius;
    int m_numSides;
    int m_numHeightSegments;
};

hkDisplayTaperedCapsule::hkDisplayTaperedCapsule(const hkVector4f& top, const hkVector4f& bottom, float topRadius, float bottomRadius, int numSides, int numHeightSegments)
    : hkDisplayGeometry(HK_DISPLAY_TAPERED_CAPSULE), m_numSides(numSides), m_numHeightSegments(numHeightSegments)
{
    m_top = top;
    m_bottom = bottom;
    m_topRadius = topRadius;
    m_bottomRadius = bottomRadius;
}
}   // namespace f4m_141aabf00

// @f4 0x141aabf90
// hkDisplayTaperedCapsule::buildGeometry   hkdisplaytaperedcapsule.cpp:24
namespace f4m_141aabfa0 {
class hkDisplayTaperedCapsule;
class hkDisplayTaperedCapsule {
public:
    virtual void buildGeometry();
};

extern uint8_t DAT_142c68178;
extern uint8_t DAT_143828620;
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkGeometryUtils_createTaperedCapsuleGeometry(uint8_t *, uint8_t *, float, float, int, int, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

struct ArrA_FUN_141aabfa0 {
    void *data;
    uint32_t size;
    uint32_t capacity;
    ArrA_FUN_141aabfa0() { data = 0; size = 0; capacity = 0x80000000; }
};

struct Base_FUN_141aabfa0 {
    const void *vtbl;
    uint32_t refs;
    Base_FUN_141aabfa0() { refs = 0xffff0001; vtbl = &DAT_142c68178; }
};

struct Obj_FUN_141aabfa0 : Base_FUN_141aabfa0 {
    ArrA_FUN_141aabfa0 a;
    ArrA_FUN_141aabfa0 b;
};

// src: PC_PDB_2019 0x141aabfa0
void hkDisplayTaperedCapsule::buildGeometry()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * v1;
    uint8_t *v2;

    v1 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    v2 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t))(**(int64_t **)((int64_t)v1 + 0x58) + 8))(*(int64_t **)((int64_t)v1 + 0x58),0x30);
    if (v2 != (uint8_t *)0x0) {
        new (v2) Obj_FUN_141aabfa0();
    }
    else {
        v2 = (uint8_t *)0x0;
    }
    *(uint8_t **)(self + 0x10) = v2;
    hkGeometryUtils_createTaperedCapsuleGeometry ((uint8_t *)(self + 0x70),(uint8_t *)(self + 0x80),*(float *)(self + 0x90), *(float *)(self + 0x94),*(int *)(self + 0x9c),*(int *)(self + 0x98), (uint8_t *)&DAT_143828620,v2);
    return;
}
}   // namespace f4m_141aabfa0

// @f4 0x141aac050
// hkDisplayTaperedCapsule::getWireframeGeometry   hkdisplaytaperedcapsule.cpp:31
namespace f4m_141aac060 {
// Empty stub: returns immediately without touching any state.
void hkDisplayTaperedCapsule_getWireframeGeometry() {
}
}   // namespace f4m_141aac060

// @f4 0x141aac060
// hkDisplayTaperedCapsule::~hkDisplayTaperedCapsule
namespace f4m_141aac070 {
void hkDisplayGeometry_dtor();

void hkDisplayTaperedCapsule_dtor(void)
{
    hkDisplayGeometry_dtor();
    return;
}
}   // namespace f4m_141aac070

// @f4 0x141aac070
// hkDisplayTaperedCapsule::operator delete   hkdisplaytaperedcapsule.h:17
namespace f4m_141aac080 {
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

void hkDisplayTaperedCapsule_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aac080

// @f4 0x141aac0c0
// hkDisplayTaperedCapsule::`scalar deleting destructor'
namespace f4m_141aac0d0 {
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

hkObj* target_141aac0d0(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aac0d0
