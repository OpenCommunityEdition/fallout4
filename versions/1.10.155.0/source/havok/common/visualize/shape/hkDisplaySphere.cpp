#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419280e0
// hkDisplaySphere::hkDisplaySphere   hkdisplaysphere.cpp:14
namespace f4m_1419280f0 {
struct Pair16_1419280f0
{
    uint64_t low;                   
    uint64_t high;                  
};

struct Shape_1419280f0
{
    __m128 field00;                 
    __m128 field10;                 
    __m128 field20;                 
    __m128 field30;                 
    uint32_t field40;               
    uint32_t unk44;                 
    uint64_t unk48;                 
    Pair16_1419280f0 field50;       
    uint32_t field60;               
    uint32_t unk64;                 
};

struct Object_1419280f0
{
    void** vtable;                  
    uint32_t field08;               
    uint32_t unk0c;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    Shape_1419280f0 shape;          
};

extern "C" {
extern void* DAT_142dd50d8[];
extern void* DAT_142dd5110[];
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern uint8_t DAT_143828650;
void hkRotationf_set(Shape_1419280f0* shape, uint8_t* data);
}

Object_1419280f0* hkDisplaySphere_ctor(Object_1419280f0* object, const __m128* vec, uint32_t value)
{
    object->field08 = 0xffff0001;
    object->unk10 = 0;
    object->shape.field40 = 1;
    object->vtable = DAT_142dd50d8;

    void** sphereVtable = DAT_142dd5110;
    Shape_1419280f0* shape = &object->shape;

    shape->field00 = DAT_143828620;
    shape->field10 = DAT_143828630;
    shape->field20 = DAT_143828640;
    shape->field30 = _mm_setzero_ps();

    object->vtable = sphereVtable;

    __m128 incoming = *vec;
    shape->field60 = value;
    memcpy(&shape->field50, &incoming, 16);

    hkRotationf_set(shape, &DAT_143828650);

    shape->field30 = *vec;
    return object;
}
}   // namespace f4m_1419280f0

// @f4 0x141928190
// hkDisplaySphere::buildGeometry   hkdisplaysphere.cpp:70
namespace f4m_1419281a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

template <class T> struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;      // 0x08
};

// src: RTTI.
struct hkGeometry : public hkReferencedObject
{
    hkGeometry() throw() {}
    virtual ~hkGeometry();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkArray<int> m_vertices;                // 0x10
    hkArray<int> m_triangles;               // 0x20
};

class hkSimdFloat32
{
public:
    float toFloat() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

class hkSphere
{
public:
    __m128 m_pos;
    hkSimdFloat32 getRadiusSimd() const
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_pos, m_pos, 0xff);
        return r;
    }
};

class hkDisplayGeometry
{
public:
    virtual ~hkDisplayGeometry();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void buildGeometry() = 0;

    char pad08[8];
    hkGeometry* m_geometry;                 // 0x10
    char pad18[0x58];
};

void subdivideRecursive(hkGeometry* geometry, int triangleIndex, float radius, int subdivisions);   // _subdivideRecursive

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    static void buildIcosahedron(hkGeometry& geometry, const hkSimdFloat32& radius);
    virtual void buildGeometry();

    hkSphere m_sphere;                      // 0x70
    int m_subdivisions;                     // 0x80
};

// src: PC_PDB_2019 0x1419281a0
void hkDisplaySphere::buildGeometry()
{
    m_geometry = new hkGeometry();
    hkSimdFloat32 r = m_sphere.getRadiusSimd();
    float radius = r.toFloat();
    buildIcosahedron(*m_geometry, r);
    int numTriangles = m_geometry->m_triangles.m_size;
    for (int i = 0; i < numTriangles; i++)
        subdivideRecursive(m_geometry, i, radius, m_subdivisions);
}
}   // namespace f4m_1419281a0

// @f4 0x1419289a0
// _subdivideRecursive   hkdisplaysphere.cpp:20
namespace f4m_1419289b0 {
struct hkGeometry : public hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};

// src: PC_PDB_2019 0x1419289b0
void _subdivideRecursive(hkGeometry *geometry, int triIndex, float radius,
                         int recursionsLeft) {
  if (recursionsLeft == 0)
    return;
  for (int i = 0; i != recursionsLeft; ++i) {
    int firstVertex = geometry->m_vertices.getSize();
    int firstTriangle = geometry->m_triangles.getSize();
    geometry->m_vertices.expandBy(3);
    geometry->m_triangles.expandBy(3);

    hkGeometry::Triangle &t = geometry->m_triangles[triIndex];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(radius);
    const hkVector4f &a = geometry->m_vertices[t.m_a];
    const hkVector4f &b = geometry->m_vertices[t.m_b];
    const hkVector4f &c = geometry->m_vertices[t.m_c];

    hkVector4f &ab = geometry->m_vertices[firstVertex];
    hkVector4f &bc = geometry->m_vertices[firstVertex + 1];
    hkVector4f &ca = geometry->m_vertices[firstVertex + 2];

    ab.setAdd(b, a);
    ab.normalize<3>();
    ab.mul(r);
    bc.setAdd(c, b);
    bc.normalize<3>();
    bc.mul(r);
    ca.setAdd(c, a);
    ca.normalize<3>();
    ca.mul(r);

    hkGeometry::Triangle &t0 = geometry->m_triangles[firstTriangle];
    hkGeometry::Triangle &t1 = geometry->m_triangles[firstTriangle + 1];
    hkGeometry::Triangle &t2 = geometry->m_triangles[firstTriangle + 2];

    t0.m_a = t.m_a;
    t0.m_b = firstVertex;
    t0.m_c = firstVertex + 2;
    t1.m_a = firstVertex;
    t1.m_b = t.m_b;
    t1.m_c = firstVertex + 1;
    t2.m_a = firstVertex + 2;
    t2.m_b = firstVertex + 1;
    t2.m_c = t.m_c;

    t.m_a = firstVertex;
    t.m_b = firstVertex + 1;
    t.m_c = firstVertex + 2;

    int childDepth = recursionsLeft - 1 - i;
    _subdivideRecursive(geometry, firstTriangle, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 1, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 2, radius, childDepth);
  }
}
}   // namespace f4m_1419289b0

// @f4 0x141928da0
// hkDisplaySphere::operator delete   hkdisplaysphere.h:17
namespace f4m_141928db0 {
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

void hkDisplaySphere_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141928db0

// @f4 0x141928df0
// hkDisplaySphere::`scalar deleting destructor'
namespace f4m_141928e00 {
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

hkObj* target_141928e00(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141928e00
