#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb210
// hclConvexPlanesShape::staticClass   hclconvexplanesshapereflection.cpp:68
namespace f4m_141dfb220 {
extern char hclConvexPlanesShapeClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclConvexPlanesShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclConvexPlanesShape_staticClass() const
{
    return &hclConvexPlanesShapeClass_f;
}
}   // namespace f4m_141dfb220

// @f4 0x141dfb220
// finishLoadedObjecthclConvexPlanesShape   hclconvexplanesshapereflection.cpp:75
namespace f4m_141dfb230 {
extern void* DAT_142e882f8[]; // ??_7hclConvexPlanesShape@@6B@

// src: RTTI (hclConvexPlanesShape, finished in place after loading: the type and the vtable)
struct hclConvexPlanesShape_141dfb230
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexPlanesShape_f(hclConvexPlanesShape_141dfb230* shape)
{
    if (shape)
    {
        shape->type = 0xb;
        shape->vtable = DAT_142e882f8;
    }
}
}   // namespace f4m_141dfb230

// @f4 0x141dfb240
// cleanupLoadedObjecthclConvexPlanesShape   hclconvexplanesshapereflection.cpp:81
namespace f4m_141dfb250 {
struct Object_141dfb250
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclConvexPlanesShape_f();
};

// Calls virtual function 0 with 0.
void Object_141dfb250::cleanupLoadedObjecthclConvexPlanesShape_f()
{
    Call(0);
}
}   // namespace f4m_141dfb250

// @f4 0x141dfb250
// getVtablehclConvexPlanesShape   hclconvexplanesshapereflection.cpp:85
namespace f4m_141dfb260 {
// src: reasoned name

extern unsigned char DAT_142e882f8[];

void* getVtablehclConvexPlanesShape_f()
{
    return DAT_142e882f8;
}
}   // namespace f4m_141dfb260

// @f4 0x141dfb260
// hclConvexPlanesShape::hclConvexPlanesShape   hclconvexplanesshape.h:82
namespace f4m_141dfb270 {
// The hclConvexPlanesShape vtable.  src: RTTI (??_7hclConvexPlanesShape@@6B@)
extern "C" uint8_t DAT_142e882f8[];

// The convex planes shape object being initialised.  src: reasoned name
struct ConvexPlanesShape
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[8];
    int32_t m_iTypeTag;   // 0x10
};

// src: reasoned name — sets the shape up as type 0xb.
ConvexPlanesShape* hclConvexPlanesShape_ctor(ConvexPlanesShape* self)
{
    self->m_pVtable = DAT_142e882f8;
    self->m_iTypeTag = 0xb;
    return self;
}
}   // namespace f4m_141dfb270

// @f4 0x141dfb280
// hclConvexPlanesShape::operator new   hclconvexplanesshape.h:20
namespace f4m_141dfb290 {
void* hclConvexPlanesShape_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfb290

// @f4 0x141dfb290
// hclConvexPlanesShape::operator delete   hclconvexplanesshape.h:20
namespace f4m_141dfb2a0 {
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
void hclConvexPlanesShape_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb2a0

// @f4 0x141dfb2e0
// hclConvexPlanesShape::`scalar deleting destructor'
namespace f4m_141dfb2f0 {
void hclConvexPlanesShape_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexPlanesShape(void* object, uint32_t flags) {
    hclConvexPlanesShape_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 224 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfb2f0

// @f4 0x141dfb340
// hclConvexPlanesShape::createTransformedShapeVirtual   hclconvexplanesshape.h:55
namespace f4m_141dfb350 {
void hclConvexPlanesShape_createTransformedShape();

void hclConvexPlanesShape_createTransformedShapeVirtual(void)
{
    hclConvexPlanesShape_createTransformedShape();
    return;
}
}   // namespace f4m_141dfb350

// @f4 0x141dfb350
// hclConvexPlanesShape::getClosestPoint4   hclconvexplanesshape.inl:12
namespace f4m_141dfb360 {
// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb360

// @f4 0x141dfb4c0
// hclConvexPlanesShape::getClosestPoint4Virtual   hclconvexplanesshape.h:55
namespace f4m_141dfb4d0 {
// Forward declarations of Havok types (not in shared headers)
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb4d0

// @f4 0x141dfb630
// hclConvexPlanesShape::getClosestPointVirtual   hclconvexplanesshape.h:55
namespace f4m_141dfb640 {
void hclConvexPlanesShape_getClosestPoint();

void hclConvexPlanesShape_getClosestPointVirtual(void)
{
    hclConvexPlanesShape_getClosestPoint();
    return;
}
}   // namespace f4m_141dfb640

// @f4 0x142b0c480
// `dynamic initializer for 'hclConvexPlanesShapeClass''   hclconvexplanesshapereflection.cpp:65
namespace f4m_142b0c490 {
extern unsigned char hclConvexPlanesShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclConvexPlanesShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclConvexPlanesShapeClass()
{
    hkClass_ctor(hclConvexPlanesShapeClass_f, "hclConvexPlanesShape", hclShapeClass, 224, 0, 0, 0, 0, hclConvexPlanesShape_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c490

// @f4 0x142b0c4f0
// `dynamic initializer for 'hclConvexPlanesShapeTypeInfo''   hclconvexplanesshapereflection.cpp:107
namespace f4m_142b0c500 {
extern const void* hclConvexPlanesShapeTypeInfo_f;
extern const void* DAT_146571b18;
extern void (*DAT_146571b20)();
extern void (*DAT_146571b28)();
extern void* DAT_146571b30;
extern unsigned __int64 DAT_146571b38;
extern char DAT_142e88330[];
extern char DAT_142e88348[];
void* getVtablehclConvexPlanesShape_f();
void finishLoadedObjecthclConvexPlanesShape_f();
void cleanupLoadedObjecthclConvexPlanesShape_f();

void init_hclConvexPlanesShapeTypeInfo()
{
	void* pResult = getVtablehclConvexPlanesShape_f();
	hclConvexPlanesShapeTypeInfo_f = DAT_142e88330;
	DAT_146571b18 = DAT_142e88348;
	DAT_146571b20 = finishLoadedObjecthclConvexPlanesShape_f;
	DAT_146571b28 = cleanupLoadedObjecthclConvexPlanesShape_f;
	DAT_146571b30 = pResult;
	DAT_146571b38 = 0xe0;
}
}   // namespace f4m_142b0c500
