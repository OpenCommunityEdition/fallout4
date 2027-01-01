#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3840
// hclPointContactPlanesShape::hclPointContactPlanesShape   hclpointcontactplanesshape.cpp:20
namespace f4m_141ec3850 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* DAT_142e9d278[];

Object* hclPointContactPlanesShape_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0xa;
	apThis->pVtable = DAT_142e9d278;
	return apThis;
}
}   // namespace f4m_141ec3850

// @f4 0x141ec3860
// hkEnum<enum hclShapeType,int>::hkEnum<enum hclShapeType,int>   hkbasetypes.h:753
namespace f4m_141ec3870 {
struct Self141ec3870 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141ec3870* hkEnum_ctor(Self141ec3870* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141ec3870

// @f4 0x141ec3870
// hclShape::hclShape   hclshape.h:49
namespace f4m_141ec3880 {
extern "C" void* DAT_142e86af8;

struct hclShape_141ec3880 {
    void* vftable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" hclShape_141ec3880* hclShape_ctor(hclShape_141ec3880* self, uint32_t arg)
{
    void* vt = &DAT_142e86af8;
    self->unk08 = 0xffff0001U;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = arg;
    return self;
}
}   // namespace f4m_141ec3880

// @f4 0x141ec3890
// hclPointContactPlanesShape::~hclPointContactPlanesShape
namespace f4m_141ec38a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void hclPointContactPlanesShape_dtor(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141ec38a0

// @f4 0x141ec38a0
// hclPointContactPlanesShape::operator delete   hclpointcontactplanesshape.h:20
namespace f4m_141ec38b0 {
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
void hclPointContactPlanesShape_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ec38b0

// @f4 0x141ec38f0
// hclPointContactPlanesShape::`scalar deleting destructor'
namespace f4m_141ec3900 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclPointContactPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclPointContactPlanesShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ec3900

// @f4 0x141ec3960
// hclPointContactPlanesShape::createTransformedShapeVirtual   hclpointcontactplanesshape.h:37
namespace f4m_141ec3970 {
class hclPointContactPlanesShape;

hclPointContactPlanesShape* hclPointContactPlanesShape_createTransformedShapeVirtual(hclPointContactPlanesShape* self)
{
    return self;
}
}   // namespace f4m_141ec3970

// @f4 0x141ec3970
// hclPointContactPlanesShape::getClosestPoint4   hclpointcontactplanesshape.inl:19
namespace f4m_141ec3980 {
struct Obj_141ec3980 {
    uint8_t unk00[0x18];
    const __m128* data;
};

void hclPointContactPlanesShape_getClosestPoint4(
    Obj_141ec3980* obj,
    const __m128* inMat,
    const __m128* offset,
    const uint16_t* idx,
    __m128* outMat,
    __m128* tmpMat,
    __m128* outVec)
{
    tmpMat[0] = obj->data[idx[0]];
    tmpMat[1] = obj->data[idx[1]];
    tmpMat[2] = obj->data[idx[2]];
    tmpMat[3] = obj->data[idx[3]];

    __m128 m0 = _mm_mul_ps(inMat[0], tmpMat[0]);
    __m128 m1 = _mm_mul_ps(inMat[1], tmpMat[1]);
    __m128 m2 = _mm_mul_ps(inMat[2], tmpMat[2]);
    __m128 m3 = _mm_mul_ps(inMat[3], tmpMat[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *outVec = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[2], tmpMat[2], 0xFF), _mm_shuffle_ps(tmpMat[3], tmpMat[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[0], tmpMat[0], 0xFF), _mm_shuffle_ps(tmpMat[1], tmpMat[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *outVec = r;
    r = _mm_add_ps(*offset, r);
    *outVec = r;

    outMat[0] = _mm_sub_ps(inMat[0], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x00), tmpMat[0]));
    outMat[1] = _mm_sub_ps(inMat[1], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x55), tmpMat[1]));
    outMat[2] = _mm_sub_ps(inMat[2], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xAA), tmpMat[2]));
    outMat[3] = _mm_sub_ps(inMat[3], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xFF), tmpMat[3]));
}
}   // namespace f4m_141ec3980

// @f4 0x141ec3ac0
// hclPointContactPlanesShape::getClosestPoint4Virtual   hclpointcontactplanesshape.h:37
namespace f4m_141ec3ad0 {
struct Obj_141ec3980 {
    uint8_t unk00[0x18];
    const __m128* data;
};

void hclPointContactPlanesShape_getClosestPoint4Virtual(
    Obj_141ec3980* obj,
    const __m128* inMat,
    const __m128* offset,
    const uint16_t* idx,
    __m128* outMat,
    __m128* tmpMat,
    __m128* outVec)
{
    tmpMat[0] = obj->data[idx[0]];
    tmpMat[1] = obj->data[idx[1]];
    tmpMat[2] = obj->data[idx[2]];
    tmpMat[3] = obj->data[idx[3]];

    __m128 m0 = _mm_mul_ps(inMat[0], tmpMat[0]);
    __m128 m1 = _mm_mul_ps(inMat[1], tmpMat[1]);
    __m128 m2 = _mm_mul_ps(inMat[2], tmpMat[2]);
    __m128 m3 = _mm_mul_ps(inMat[3], tmpMat[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *outVec = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[2], tmpMat[2], 0xFF), _mm_shuffle_ps(tmpMat[3], tmpMat[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[0], tmpMat[0], 0xFF), _mm_shuffle_ps(tmpMat[1], tmpMat[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *outVec = r;
    r = _mm_add_ps(*offset, r);
    *outVec = r;

    outMat[0] = _mm_sub_ps(inMat[0], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x00), tmpMat[0]));
    outMat[1] = _mm_sub_ps(inMat[1], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x55), tmpMat[1]));
    outMat[2] = _mm_sub_ps(inMat[2], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xAA), tmpMat[2]));
    outMat[3] = _mm_sub_ps(inMat[3], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xFF), tmpMat[3]));
}
}   // namespace f4m_141ec3ad0

// @f4 0x141ec3c70
// hclPointContactPlanesShape::getClosestPointVirtual   hclpointcontactplanesshape.h:37
namespace f4m_141ec3c80 {
struct Vector4Table_141ec3c80
{
    uint8_t unk00[0x18];
    __m128* values;
};

void hclPointContactPlanesShape_getClosestPointVirtual(Vector4Table_141ec3c80* table, const __m128* lhs, const __m128* addend, uint16_t index, __m128* outDelta, __m128* outTranslation, __m128* outBlend)
{
    __m128 selected = table->values[index];
    *outTranslation = selected;

    __m128 product = _mm_mul_ps(*lhs, selected);
    __m128 swapped = _mm_unpackhi_ps(product, selected);
    product = _mm_shuffle_ps(product, swapped, 0xc4);

    __m128 half = _mm_shuffle_ps(product, product, 0x4e);
    half = _mm_add_ps(half, product);
    __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
    quarter = _mm_add_ps(quarter, half);
    quarter = _mm_add_ps(quarter, *addend);

    *outBlend = quarter;

    __m128 delta = _mm_sub_ps(*lhs, _mm_mul_ps(*outTranslation, quarter));
    *outDelta = delta;
}
}   // namespace f4m_141ec3c80
