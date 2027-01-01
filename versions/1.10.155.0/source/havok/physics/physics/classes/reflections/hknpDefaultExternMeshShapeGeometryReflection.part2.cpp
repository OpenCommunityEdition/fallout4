#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05ac0
// finishLoadedObjecthknpDefaultExternMeshShapeGeometry   hknpdefaultexternmeshshapegeometryreflection.cpp:70
namespace f4m_141e05ad0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e90148;

void finishLoadedObjecthknpDefaultExternMeshShapeGeometry_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e90148;
    }
}
}   // namespace f4m_141e05ad0

// @f4 0x141e05ae0
// cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry   hknpdefaultexternmeshshapegeometryreflection.cpp:76
namespace f4m_141e05af0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05af0

// @f4 0x141e05af0
// getVtablehknpDefaultExternMeshShapeGeometry   hknpdefaultexternmeshshapegeometryreflection.cpp:80
namespace f4m_141e05b00 {
// src: reasoned name

extern unsigned char DAT_142e90148[];

void* getVtablehknpDefaultExternMeshShapeGeometry_f()
{
    return DAT_142e90148;
}
}   // namespace f4m_141e05b00

// @f4 0x141e05b10
// hknpDefaultExternMeshShapeGeometry::hknpDefaultExternMeshShapeGeometry   hknpdefaultexternmeshshapegeometry.h:34
namespace f4m_141e05b20 {
struct DispatchObject141e05b20 { const void* dispatch; };
extern const char DAT_142e90148[];

DispatchObject141e05b20* hknpDefaultExternMeshShapeGeometry_ctor(DispatchObject141e05b20* self)
{
    self->dispatch = DAT_142e90148;
    return self;
}
}   // namespace f4m_141e05b20

// @f4 0x141e05b20
// hknpExternMeshShapeGeometry::hknpExternMeshShapeGeometry   hknpexternmeshshape.inl:16
namespace f4m_141e05b30 {
struct DispatchObject141e05b30 { const void* dispatch; };
extern const char DAT_142e900f8[];

DispatchObject141e05b30* hknpExternMeshShapeGeometry_ctor(DispatchObject141e05b30* self)
{
    self->dispatch = DAT_142e900f8;
    return self;
}
}   // namespace f4m_141e05b30

// @f4 0x141e05cc0
// hknpDefaultExternMeshShapeGeometry::`scalar deleting destructor'
namespace f4m_141e05cd0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141e05cd0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Heap_141e05cd0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_141e05cd0 {
    uint64_t f0[11];
    Heap_141e05cd0* m_heap;
};

struct hkRefObj_141e05cd0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141e05cd0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_141e05cd0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_141e05cd0* m_nameReg;

    void* hknpDefaultExternMeshShapeGeometry_scalar_deleting_destructor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 32 : m_memSizeAndFlags;
            Router_141e05cd0* r = reinterpret_cast<Router_141e05cd0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_141e05cd0(Wrapper_141e05cd0* w, uint32_t flags) {
    return w->hknpDefaultExternMeshShapeGeometry_scalar_deleting_destructor(flags);
}
}   // namespace f4m_141e05cd0

// @f4 0x141e05dd0
// hknpDefaultExternMeshShapeGeometry::getNumTriangles   hknpdefaultexternmeshshapegeometry.h:42
namespace f4m_141e05de0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hknpDefaultExternMeshShapeGeometry_getNumTriangles(Object* apArg1)
{
    return apArg1->m10->m28;
}
}   // namespace f4m_141e05de0

// @f4 0x141e05de0
// hknpDefaultExternMeshShapeGeometry::getTriangleShapeTag   hknpdefaultexternmeshshapegeometry.h:52
namespace f4m_141e05df0 {
struct hkGeometryTriangle { int m_a, m_b, m_c; uint16_t m_material; uint16_t pad; };
template <class T> struct hkArrayBase { T* m_data; int m_size; int m_capacityAndFlags; };
class hkGeometry {
public:
    uint64_t vtbl, refs;
    hkArrayBase<float[4]> m_vertices;              // 10
    hkArrayBase<hkGeometryTriangle> m_triangles;   // 20
};
template <class T> class hkRefPtr { public: T* operator->() const { return m_pntr; } T* m_pntr; };
class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual uint16_t getTriangleShapeTag(int index) const;
    uint64_t refs;
};
class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
public:
    virtual uint16_t getTriangleShapeTag(int index) const;
    hkRefPtr<hkGeometry> m_geometry;   // 10
};

// src: PC_PDB_2019 0x141e05df0
uint16_t hknpDefaultExternMeshShapeGeometry::getTriangleShapeTag(int index) const {
    return m_geometry->m_triangles.m_data[index].m_material;
}
}   // namespace f4m_141e05df0

// @f4 0x141e05e00
// hknpDefaultExternMeshShapeGeometry::getTriangleVertices   hknpdefaultexternmeshshapegeometry.h:47
namespace f4m_141e05e10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef __m128 hkVector4f;

struct Triangle
{
    int32_t vertex0;
    int32_t vertex1;
    int32_t vertex2;
    uint8_t unknown00c[0x4];
};

struct hkGeometry
{
    uint8_t unknown000[0x10];
    hkVector4f* vertices;
    uint8_t unknown018[0x8];
    Triangle* triangles;
};

struct hknpExternMeshShapeGeometry
{
    uint8_t unknown000[0x10];
};

struct hknpDefaultExternMeshShapeGeometry : hknpExternMeshShapeGeometry
{
    hkGeometry* geometry;
};

void hknpDefaultExternMeshShapeGeometry_getTriangleVertices(const hknpDefaultExternMeshShapeGeometry* object, int index, hkVector4f* verticesOut)
{
    const hkGeometry* geometry = object->geometry;
    verticesOut[0] = geometry->vertices[geometry->triangles[index].vertex0];
    verticesOut[1] = geometry->vertices[geometry->triangles[index].vertex1];
    verticesOut[2] = geometry->vertices[geometry->triangles[index].vertex2];
}
}   // namespace f4m_141e05e10

// @f4 0x142b104f0
// `dynamic initializer for 'hknpDefaultExternMeshShapeGeometryClass''   hknpdefaultexternmeshshapegeometryreflection.cpp:60
namespace f4m_142b10500 {
extern unsigned char hknpDefaultExternMeshShapeGeometryClass_Members[];
extern unsigned char hknpExternMeshShapeGeometryClass[];
extern unsigned char hknpDefaultExternMeshShapeGeometryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpDefaultExternMeshShapeGeometryClass_f, "hknpDefaultExternMeshShapeGeometry", hknpExternMeshShapeGeometryClass, 32, 0, 0, 0, 0, hknpDefaultExternMeshShapeGeometryClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10500

// @f4 0x142b10560
// `dynamic initializer for 'hknpDefaultExternMeshShapeGeometryTypeInfo''   hknpdefaultexternmeshshapegeometryreflection.cpp:102
namespace f4m_142b10570 {
extern const char* hknpDefaultExternMeshShapeGeometryTypeInfo_f;
extern const char* DAT_146574608;
extern void* DAT_146574610;
extern void* DAT_146574618;
extern void* DAT_146574620;
extern unsigned __int64 DAT_146574628;
void* getVtablehknpDefaultExternMeshShapeGeometry_f();
void finishLoadedObjecthknpDefaultExternMeshShapeGeometry_f(void* apObject);
void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry_f(void* apObject);

void init_hknpDefaultExternMeshShapeGeometryTypeInfo()
{
	void* pType = getVtablehknpDefaultExternMeshShapeGeometry_f();
	hknpDefaultExternMeshShapeGeometryTypeInfo_f = "hknpDefaultExternMeshShapeGeometry";
	DAT_146574608 = "!hknpDefaultExternMeshShapeGeometry";
	DAT_146574610 = finishLoadedObjecthknpDefaultExternMeshShapeGeometry_f;
	DAT_146574618 = cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry_f;
	DAT_146574620 = pType;
	DAT_146574628 = 0x20;
}
}   // namespace f4m_142b10570
