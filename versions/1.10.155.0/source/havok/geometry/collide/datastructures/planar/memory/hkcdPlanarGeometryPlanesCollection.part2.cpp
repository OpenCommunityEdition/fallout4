#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x141f22760
// hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollection.cpp:20
namespace f4m_141f22770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection {
public:
    char pad[0x28];
    hkCriticalSection(int spinCount = 0);
    static void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};

struct hkArrayBaseStub {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArrayBaseStub() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    __m128 m_offsetAndScale;
    hkArrayBaseStub m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;

    hkcdPlanarGeometryPlanesCollection();
protected:
    void createBoundaryPlanes();
};

// src: PC_PDB_2019 0x141f22770
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection()
    : m_cache(0)
{
    m_criticalAccess = new hkCriticalSection(0);
    m_offsetAndScale = _mm_setzero_ps();
    createBoundaryPlanes();
}
}   // namespace f4m_141f22770

// @f4 0x141f227f0
// hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollection.cpp:34
namespace f4m_141f22800 {
class hkCriticalSection {
public:
    CRITICAL_SECTION m_section;
    hkCriticalSection(int spinCount);
    static void* operator new(hk_size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(size)); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
    hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity);
    virtual ~hkcdPlanarGeometryPlanesCollection();
    protected: void createBoundaryPlanes();
};
// src: PC_PDB_2019 0x141f22800
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity)
    : m_cache(0), m_criticalAccess(new hkCriticalSection(0)) {
    hkVector4f minimum, maximum, extent;
    minimum.setSub(origMaxAabb.m_min, hkVector4f::getConstant<HK_QUADREAL_1>());
    maximum.setAdd(origMaxAabb.m_max, hkVector4f::getConstant<HK_QUADREAL_1>());
    extent.setSub(maximum, minimum);
    hkSimdFloat32 extentMax = extent.horizontalMax<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    int roundedExtent;
    extentMax.storeSaturateInt32(&roundedExtent);
    int value = hkMath::max2(1, roundedExtent + 1);
    int exponent = hkMath::countLeadingZeros(hkUint32(value)) - 9;
    hkSimdFloat32 scale; scale.setFromInt32(1 << exponent);
    m_offsetAndScale = minimum;
    m_offsetAndScale.setW(scale);
    if (initialPlaneCapacity) m_planes.reserve(initialPlaneCapacity + 6);
    createBoundaryPlanes();
}

}   // namespace f4m_141f22800

// @f4 0x141f22f00
// hkcdPlanarGeometryPlanesCollection::~hkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollection.cpp:100
namespace f4m_141f22f10 {
// Provenance-backed name from the 2019-10-20 PC development build symbols.
// src: PC_PDB_2019 0x141f22f10

extern "C" {
    __declspec(dllimport) void DeleteCriticalSection(void* criticalSection);
    __declspec(dllimport) void* TlsGetValue(unsigned long index);
    extern unsigned long hkMemoryRouter_s_memoryRouter;
}

// The thread memory allocator reached through the game's TLS slot.
struct ThreadAllocatorVtable {
    void* unused[2];
    void (*deallocate)(void* allocator, void* block, unsigned int bytes);
};
struct ThreadAllocator {
    ThreadAllocatorVtable* vtable;
};
struct ThreadMemory {
    unsigned char reserved[0x58];
    ThreadAllocator* allocator;
};

// Free a block through the thread's allocator.
static inline void hkThreadFree(void* block, unsigned int bytes)
{
    ThreadMemory* memory = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadAllocator* allocator = memory->allocator;
    allocator->vtable->deallocate(allocator, block, bytes);
}

struct HeapAllocatorVtable {
    void* unused[4];
    void (*deallocateBlock)(void* allocator, void* block, unsigned int bytes);
};
struct HeapAllocator {
    HeapAllocatorVtable* vtable;
};
extern "C" HeapAllocator hkContainerHeapAllocator_s_alloc;

// Havok's array: data pointer, element count, allocated capacity.
template <class T, unsigned int BytesPerItem>
struct hkArray {
    T* data;
    unsigned int count;
    unsigned int capacity;

    ~hkArray()
    {
        unsigned int cap = capacity;
        count = 0;
        if ((int)cap >= 0) {
            hkContainerHeapAllocator_s_alloc.vtable->deallocateBlock(&hkContainerHeapAllocator_s_alloc, data,
                                                   (cap & 0x3fffffffu) * BytesPerItem);
        }
        data = 0;
        capacity = 0x80000000u;
    }
};

struct Plane {
    unsigned char reserved[64];
};

struct OrientationCache {
    hkArray<unsigned char, 16> entries;
    unsigned char reserved[32];
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int referenceCount;
};

struct hkVector4f {
    float x, y, z, w;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f offsetAndScale;
    hkArray<Plane, 64> planes;
    OrientationCache* cache;
    void* criticalAccess;
};

// src: PC_PDB_2019 0x141f22f10
hkcdPlanarGeometryPlanesCollection::~hkcdPlanarGeometryPlanesCollection()
{
    void* section = criticalAccess;
    if (section) {
        DeleteCriticalSection(section);
        hkThreadFree(section, 0x28);
    }

    OrientationCache* orientationCache = cache;
    if (orientationCache) {
        orientationCache->~OrientationCache();
        hkThreadFree(orientationCache, 0x30);
        cache = 0;
    }
}
}   // namespace f4m_141f22f10
