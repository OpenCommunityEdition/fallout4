#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141a94e30
// hkDisplaySerializeIStream::hkDisplaySerializeIStream   hkdisplayserializeistream.cpp:28
namespace f4m_141a94e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e02f38[];
void hkIArchive_ctor(void*, void*, int);

void* hkDisplaySerializeIStream_ctor(Object* apArg1, void* apArg2)
{
    hkIArchive_ctor(apArg1, apArg2, 0);
    apArg1->m0 = DAT_142e02f38;
    return apArg1;
}
}   // namespace f4m_141a94e40

// @f4 0x141a94e60
// hkDisplaySerializeIStream::readQuadVector4   hkdisplayserializeistream.cpp:32
namespace f4m_141a94e70 {
// hkDisplaySerializeIStream::readQuadVector4: reads x, y, z of a vector and clears w.
// src: symbol map (?readQuadVector4@hkDisplaySerializeIStream@@QEAAXAEAVhkVector4f@@@Z)

class hkVector4f
{
public:
    float m_quad[4];
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
};

void hkDisplaySerializeIStream::readQuadVector4(hkVector4f& v)
{
    readArrayGeneric(&v, 4, 3);
    v.m_quad[3] = 0.0f;
}
}   // namespace f4m_141a94e70

// @f4 0x141a94e90
// hkDisplaySerializeIStream::readTransform   hkdisplayserializeistream.cpp:38
namespace f4m_141a94ea0 {
// src: PC_PDB_2019 0x141a94ea0
extern const float DAT_142c48d60;
class hkVector4f { public: __m128 q; };
class hkQuaternionf { public: __declspec(align(16)) float v[4]; };
class hkRotationf {
public:
  __declspec(align(16)) float m[12];
  void set(const hkQuaternionf& q);
};
class hkTransformf {
public:
  hkRotationf m_rotation;
  hkVector4f m_translation;
};
class hkIArchive {
public:
  void readArrayGeneric(void* p, int size, int count);
};
class hkDisplaySerializeIStream : public hkIArchive {
public:
  void readTransform(hkTransformf& t);
};
void hkDisplaySerializeIStream::readTransform(hkTransformf& t)
{
  hkVector4f trans;
  readArrayGeneric(&trans, 4, 3);
  ((float*)&trans)[3] = DAT_142c48d60;
  hkQuaternionf q;
  readArrayGeneric(&q, 4, 4);
  _mm_store_ps((float*)&t.m_translation, _mm_load_ps((float*)&trans));
  t.m_rotation.set(q);
}
}   // namespace f4m_141a94ea0

// @f4 0x141a94f00
// hkDisplaySerializeIStream::readTriangle   hkdisplayserializeistream.cpp:58
namespace f4m_141a94f10 {
struct IntTriple_141a94f10
{
    int x;  
    int y;  
    int z;  
};
void hkIArchive_readArrayGeneric(void*,void**,int,int);

void hkDisplaySerializeIStream_readTriangle(void* stream, IntTriple_141a94f10* out)
{
    int value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->x = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->y = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->z = value;
}
}   // namespace f4m_141a94f10

// @f4 0x141a94f80
// hkDisplaySerializeIStream::readGeometry   hkdisplayserializeistream.cpp:77
namespace f4m_141a94f90 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;  // 10
    hkArray<Triangle> m_triangles;   // 20
};

class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);

    hkInt32 read32()
    {
        hkInt32 i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }

    char pad00[0x20];
};

class hkDisplaySerializeIStream : public hkIArchive {
public:
    void readGeometry(hkGeometry& g);
    void readTriangle(hkGeometry::Triangle& t);
    void readVectorArray(hkArray<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a94f90
void hkDisplaySerializeIStream::readGeometry(hkGeometry& g)
{
    readVectorArray(g.m_vertices);
    int numTriangles = read32();
    for (int i = 0; i < numTriangles; i++) {
        readTriangle(*g.m_triangles.expandBy(1));
    }
}
}   // namespace f4m_141a94f90

// @f4 0x141a95050
// hkDisplaySerializeIStream::readVectorArray   hkdisplayserializeistream.cpp:66
namespace f4m_141a95060 {
// src: PC_PDB_2019 0x141a95060 (Havok/Common/Visualize/Serialize/hkDisplaySerializeIStream.cpp)
// hkDisplaySerializeIStream::readVectorArray: reads an element count, then appends that many vectors read with
// readQuadVector4.

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
struct hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>, the parts used here)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return 0;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        const int oldSize = m_size;
        _reserve(alloc, oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;                // 00
    int m_size;               // 08
    int m_capacityAndFlags;   // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(typename Allocator::Allocator().get(this), n); }
};

// src: PC_PDB_2019 (hkIArchive)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);

    int read32()
    {
        int i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }
};

// src: PC_PDB_2019 (hkDisplaySerializeIStream)
class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
    void readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v);
};

// src: PC_PDB_2019 0x141a95060
void hkDisplaySerializeIStream::readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v)
{
    int numElems = read32();
    for (int i = 0; i < numElems; ++i)
    {
        readQuadVector4(*v.expandBy(1));
    }
}
}   // namespace f4m_141a95060

// @f4 0x141a959e0
// hkDisplaySerializeIStream::readHash   hkdisplayserializeistream.cpp:309
namespace f4m_141a959f0 {
void hkIArchive_readArrayGeneric(void* self, void** out, int count, int flags);

void hkDisplaySerializeIStream_readHash(void* self, void* dest)
{
    void* result;
    hkIArchive_readArrayGeneric(self, &result, 8, 1);
    *(void**)dest = result;
}
}   // namespace f4m_141a959f0

// @f4 0x141a95a20
// hkDisplaySerializeIStream::readAabb   hkdisplayserializeistream.cpp:314
namespace f4m_141a95a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkDisplaySerializeIStream_readQuadVector4(void*, void*);

void hkDisplaySerializeIStream_readAabb(void* apArg1, Object* apArg2)
{
    hkDisplaySerializeIStream_readQuadVector4(apArg1, apArg2);
    hkDisplaySerializeIStream_readQuadVector4(apArg1, &apArg2->m10);
}
}   // namespace f4m_141a95a30

// @f4 0x141a95a50
// hkResource::getContents<hkMemoryMeshBody>   hkresource.inl:16
namespace f4m_141a95a60 {
struct GlobalVtbl_141a95a60
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Global_141a95a60
{
    GlobalVtbl_141a95a60* vtbl;
};

struct TargetVtbl_141a95a60
{
    uint8_t unk00[0x38];
    void* (*invoke)(void* self, void* a, void* b);
};

struct Target_141a95a60
{
    TargetVtbl_141a95a60* vtbl;
};

extern Global_141a95a60* hkSingleton_s_instance;

void* hkMemoryMeshBody_staticClass();
void* hkClass_getName(void* arg);

void* hkResource_getContents(Target_141a95a60* self)
{
    void* global = hkSingleton_s_instance->vtbl->get(hkSingleton_s_instance);
    TargetVtbl_141a95a60* vtbl = self->vtbl;
    void* a = hkClass_getName(hkMemoryMeshBody_staticClass());
    return vtbl->invoke(self, a, global);
}
}   // namespace f4m_141a95a60

// @f4 0x141a95b10
// hkDisplayCone::operator new   hkdisplaycone.h:17
namespace f4m_141a95b20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayCone_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b20

// @f4 0x141a95b40
// hkDisplayCylinder::operator new   hkdisplaycylinder.h:17
namespace f4m_141a95b50 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayCylinder_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b50

// @f4 0x141a95b70
// hkDisplayMesh::operator new   hkdisplaymesh.h:21
namespace f4m_141a95b80 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayMesh_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b80

// @f4 0x141a95ba0
// hkDisplayPlane::operator new   hkdisplayplane.h:17
namespace f4m_141a95bb0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayPlane_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95bb0

// @f4 0x141a95bd0
// hkDisplaySemiCircle::operator new   hkdisplaysemicircle.h:16
namespace f4m_141a95be0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplaySemiCircle_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95be0

// @f4 0x141a95c00
// hkDisplayTaperedCapsule::operator new   hkdisplaytaperedcapsule.h:17
namespace f4m_141a95c10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayTaperedCapsule_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95c10

// @f4 0x141a95ce0
// hkIArchive::read8   hkiarchive.inl:12
namespace f4m_141a95cf0 {
void hkIArchive_readArrayGeneric(void*, void*, int, int);

int hkIArchive_read8(void* apArg1)
{
    unsigned char tmp;
    hkIArchive_readArrayGeneric(apArg1, &tmp, 1, 1);
    return tmp;
}
}   // namespace f4m_141a95cf0
