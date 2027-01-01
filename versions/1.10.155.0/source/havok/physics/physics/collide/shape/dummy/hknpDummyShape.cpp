#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e25080
// hknpDummyShape::hknpDummyShape   hknpdummyshape.cpp:16
namespace f4m_141e25090 {
extern __m128 DAT_143828470;

struct RefCount_141e25090
{
    RefCount_141e25090() : value(0xffff0001) {}
    uint32_t value;
};

class ReferencedBase_141e25090
{
public:
    virtual void unk00() {}

    RefCount_141e25090 m_memSizeAndRefCount;
};

union ShapeHeader_141e25090
{
    uint64_t all;
    float values[2];
};

// src: RTTI
class hknpShape : public ReferencedBase_141e25090
{
public:
    hknpShape()
    {
        header.all = 0;
        properties = 0;
        userData = 0;
    }

    ShapeHeader_141e25090 header;
    uint64_t userData;
    uint64_t properties;
};

struct Bounds_141e25090
{
    __m128 m_min;
    __m128 m_max;
};

struct hknpShapeSignals_141e25090
{
    hknpShapeSignals_141e25090() : first(0), second(0) {}

    void* first;
    void* second;
};

// src: RTTI
class hknpDummyShape : public hknpShape
{
public:
    hknpDummyShape();

    Bounds_141e25090 m_aabb;
    hknpShapeSignals_141e25090 m_signals;
};

// src: PC_PDB_2019 0x141e25090
hknpDummyShape::hknpDummyShape()
{
    m_aabb.m_min = DAT_143828470;
    m_aabb.m_max = DAT_143828470;
    header.values[1] = 1.0f;
}
}   // namespace f4m_141e25090

// @f4 0x141e250d0
// hknpDummyShape::hknpDummyShape   hknpdummyshape.cpp:23
namespace f4m_141e250e0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* DAT_142e9b938[];
void hknpShape_ctor(Object* apThis);

Object* hknpDummyShape_ctor(Object* apThis)
{
	hknpShape_ctor(apThis);
	apThis->pVtable = DAT_142e9b938;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141e250e0

// @f4 0x141e25110
// hknpDummyShape::~hknpDummyShape   hknpdummyshape.cpp:28
namespace f4m_141e25120 {
extern uint8_t DAT_142e9b938[];

void hkSignal0_fire(void* member);
void hkSignal_destroy(void* member);
void hknpShape_dtor(void* self);

// The two-pointer tail of the shape, destroyed with the shape.
struct hknpDummyShapeTail {
    void* first;   // 0x50
    void* second;  // 0x58
};

struct hknpDummyShape {
    uint8_t unknown00[0x50];
    hknpDummyShapeTail tail;   // 0x50
};

// Destroys the shape's tail and then its base.  src: reasoned name (RTTI: hknpDummyShape)
void hknpDummyShape_dtor(hknpDummyShape* self)
{
    *(void**)self = DAT_142e9b938;
    hkSignal0_fire(&self->tail.second);
    hkSignal_destroy(&self->tail.second);
    hkSignal_destroy(&self->tail.first);
    hknpShape_dtor(self);
}
}   // namespace f4m_141e25120

// @f4 0x141e251b0
// hknpDummyShape::setHalfExtents   hknpdummyshape.cpp:33
namespace f4m_141e251c0 {
struct hkVector4f { __m128 m_quad; };
struct hkAabb { hkVector4f m_min; hkVector4f m_max; };

extern "C" void hknpDummyShape_setAabb(void* shape, const hkAabb& aabb);

class hknpDummyShape {
public:
    void setHalfExtents(const hkVector4f& halfExtents);
};

// src: PC_PDB_2019 0x141e251c0
void hknpDummyShape::setHalfExtents(const hkVector4f& halfExtents)
{
    hkAabb aabb;
    __m128 v = halfExtents.m_quad;
    aabb.m_max.m_quad = v;
    __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    aabb.m_min.m_quad = _mm_xor_ps(v, signs);
    hknpDummyShape_setAabb(this, aabb);
}
}   // namespace f4m_141e251c0

// @f4 0x141e25240
// hknpDummyShape::calcAabb   hknpdummyshape.cpp:63
namespace f4m_141e25250 {
void hkAabbUtil_calcAabb(__int64, __int64);

float hknpDummyShape_calcAabb(__int64 obj, __int64 value, __int64 obj2)
{
    hkAabbUtil_calcAabb(value, obj + 48);
    __m128 value2 = _mm_load_ss((float*)((char*)obj + 0x14));
    __m128 value3 = *(__m128*)obj2;
    __m128 value4 = _mm_shuffle_ps(value2, value2, 0);
    __m128 value5 = value4;
    __m128 value6 = _mm_sub_ps(value3, value4);
    __m128 value7 = _mm_add_ps(value5, *(__m128*)((char*)obj2 + 0x10));
    *(__m128*)obj2 = value6;
    *(__m128*)((char*)obj2 + 0x10) = value7;
    return (float)_mm_cvtss_f32(value7);
}
}   // namespace f4m_141e25250

// @f4 0x141e25290
// hknpDummyShape::operator delete   hknpdummyshape.h:23
namespace f4m_141e252a0 {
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

void hknpDummyShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e252a0

// @f4 0x141e252e0
// hknpDummyShape::`scalar deleting destructor'
namespace f4m_141e252f0 {
// src: PC_PDB_2019 0x141e252f0
// hknpDummyShape's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hknpDummyShape;

// The destructor, bound in the shared symbol map as a free function.
void hknpDummyShape_dtor(hknpDummyShape* apShape);

struct __declspec(novtable) hknpDummyShape : public hkReferencedObject
{
public:
    virtual ~hknpDummyShape();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpDummyShape) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hknpDummyShape_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpDummyShape::hknpDummyShape_scalar_deleting_destructor(unsigned int auiFlags)
{
    hknpDummyShape_dtor(this);
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141e252f0

// @f4 0x141e25340
// hknpDummyShape::calcSize   hknpdummyshape.h:54
namespace f4m_141e25350 {
// src: PC_PDB_2019 0x141e25350
// hknpDummyShape::getType - virtual slot 5; returns the hknpShapeType enum value 0x60.
int hknpDummyShape_calcSize()
{
    return 0x60;
}
}   // namespace f4m_141e25350

// @f4 0x141e25350
// hknpDummyShape::castRayImpl   hknpdummyshape.h:62
namespace f4m_141e25360 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_castRayImpl() {
}
}   // namespace f4m_141e25360

// @f4 0x141e25360
// hknpDummyShape::getMutationSignals   hknpdummyshape.h:51
namespace f4m_141e25370 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hknpDummyShape_getMutationSignals(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141e25370

// @f4 0x141e25370
// hknpDummyShape::getType   hknpdummyshape.h:48
namespace f4m_141e25380 {
// hknpDummyShape::getType returns the shape type of a dummy shape.
// The type enumeration value for a dummy shape is 15.
extern "C" int hknpDummyShape_getType(void* self)
{
    return 15;
}
}   // namespace f4m_141e25380

// @f4 0x141e25380
// hknpDummyShape::queryAabbImpl   hknpdummyshape.h:74
namespace f4m_141e25390 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl() {
}
}   // namespace f4m_141e25390

// @f4 0x141e25390
// hknpDummyShape::queryAabbImpl   hknpdummyshape.h:80
namespace f4m_141e253a0 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl_2() {
}
}   // namespace f4m_141e253a0

// @f4 0x141e253a0
// hknpDummyShape::queryPointImpl   hknpdummyshape.h:68
namespace f4m_141e253b0 {
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryPointImpl() {
}
}   // namespace f4m_141e253b0

// @f4 0x141e253b0
// hkAabb::setFromPoint   hkaabb.h:38
namespace f4m_141e253c0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    // src: PC_PDB_2019 0x141e253c0
    void setFromPoint(const hkVector4f& x);
};

void hkAabb::setFromPoint(const hkVector4f& x) {
    m_min.m_quad = x.m_quad;
    m_max.m_quad = x.m_quad;
}
}   // namespace f4m_141e253c0
