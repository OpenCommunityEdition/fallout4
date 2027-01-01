#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a5e830
// finishLoadedObjecthkcdDynamicTreeDefaultTree32Storage   internalhkcddynamictreereflection.cpp:91
namespace f4m_141a5e840 {
void finishLoadedObjecthkcdDynamicTreeDefaultTree32Storage_f()
{
}
}   // namespace f4m_141a5e840

// @f4 0x141a5e840
// cleanupLoadedObjecthkcdDynamicTreeDefaultTree32Storage   internalhkcddynamictreereflection.cpp:97
namespace f4m_141a5e850 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e850)

struct hkMemoryAllocator_141a5e850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5e850 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5e850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e850*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e850<Elem_141a5e850>;
}   // namespace f4m_141a5e850

// @f4 0x141a5e8b0
// finishLoadedObjecthkcdDynamicTreeDefaultTree48Storage   internalhkcddynamictreereflection.cpp:141
namespace f4m_141a5e8c0 {
void finishLoadedObjecthkcdDynamicTreeDefaultTree48Storage_f()
{
}
}   // namespace f4m_141a5e8c0

// @f4 0x141a5e8c0
// cleanupLoadedObjecthkcdDynamicTreeDefaultTree48Storage   internalhkcddynamictreereflection.cpp:147
namespace f4m_141a5e8d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5e8d0)

struct hkMemoryAllocator_141a5e8d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5e8d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5e8d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5e8d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e8d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e8d0<Elem_141a5e8d0>;
}   // namespace f4m_141a5e8d0

// @f4 0x141a5e930
// finishLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage   internalhkcddynamictreereflection.cpp:191
namespace f4m_141a5e940 {
void finishLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage_f()
{
}
}   // namespace f4m_141a5e940

// @f4 0x141a5e940
// cleanupLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage   internalhkcddynamictreereflection.cpp:197
namespace f4m_141a5e950 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e950)

struct hkMemoryAllocator_141a5e950 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5e950 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5e950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e950*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e950<Elem_141a5e950>;
}   // namespace f4m_141a5e950

// @f4 0x141a5e9b0
// finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage   internalhkcddynamictreereflection.cpp:241
namespace f4m_141a5e9c0 {
// src: PC_PDB_2019 0x141a5e9c0
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage_f();
};

void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage_f() {}
}   // namespace f4m_141a5e9c0

// @f4 0x141a5e9c0
// cleanupLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage   internalhkcddynamictreereflection.cpp:247
namespace f4m_141a5e9d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e9d0)

struct hkMemoryAllocator_141a5e9d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5e9d0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5e9d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e9d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e9d0<Elem_141a5e9d0>;
}   // namespace f4m_141a5e9d0

// @f4 0x141a5ea30
// finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16   internalhkcddynamictreereflection.cpp:296
namespace f4m_141a5ea40 {
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_f()
{
}
}   // namespace f4m_141a5ea40

// @f4 0x141a5ea40
// cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16   internalhkcddynamictreereflection.cpp:302
namespace f4m_141a5ea50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ea50)

struct hkMemoryAllocator_141a5ea50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ea50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ea50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ea50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ea50<Elem_141a5ea50>;
}   // namespace f4m_141a5ea50

// @f4 0x141a5eab0
// finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32   internalhkcddynamictreereflection.cpp:351
namespace f4m_141a5eac0 {
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_f()
{
}
}   // namespace f4m_141a5eac0

// @f4 0x141a5eac0
// cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32   internalhkcddynamictreereflection.cpp:357
namespace f4m_141a5ead0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ead0)

struct hkMemoryAllocator_141a5ead0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ead0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5ead0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5ead0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ead0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ead0<Elem_141a5ead0>;
}   // namespace f4m_141a5ead0

// @f4 0x141a5eb30
// finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16   internalhkcddynamictreereflection.cpp:406
namespace f4m_141a5eb40 {
// src: PC_PDB_2019 0x141a5eb40
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16(
    void* p, void* finishing)
{
}
}   // namespace f4m_141a5eb40

// @f4 0x141a5eb40
// cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16   internalhkcddynamictreereflection.cpp:412
namespace f4m_141a5eb50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eb50)

struct hkMemoryAllocator_141a5eb50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5eb50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5eb50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5eb50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5eb50<Elem_141a5eb50>;
}   // namespace f4m_141a5eb50

// @f4 0x141a5ebb0
// finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr   internalhkcddynamictreereflection.cpp:461
namespace f4m_141a5ebc0 {
// src: PC_PDB_2019 0x141a5ebc0
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr(
    void* p, void* finishing)
{
}
}   // namespace f4m_141a5ebc0

// @f4 0x141a5ebc0
// cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr   internalhkcddynamictreereflection.cpp:467
namespace f4m_141a5ebd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ebd0)

struct hkMemoryAllocator_141a5ebd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ebd0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5ebd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ebd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ebd0<Elem_141a5ebd0>;
}   // namespace f4m_141a5ebd0

// @f4 0x141a5ed80
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::~DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>
namespace f4m_141a5ed90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ed90)

struct hkMemoryAllocator_141a5ed90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ed90 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ed90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ed90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ed90<Elem_141a5ed90>;
}   // namespace f4m_141a5ed90

// @f4 0x141a5ede0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>
namespace f4m_141a5edf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5edf0)

struct hkMemoryAllocator_141a5edf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5edf0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5edf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5edf0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5edf0<Elem_141a5edf0>;
}   // namespace f4m_141a5edf0

// @f4 0x141a5ee40
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16>::~Tree<hkcdDynamicTree::DynamicStorageInt16>
namespace f4m_141a5ee50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ee50)

struct hkMemoryAllocator_141a5ee50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ee50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ee50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ee50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ee50<Elem_141a5ee50>;
}   // namespace f4m_141a5ee50

// @f4 0x141a5eea0
// hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a5eeb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eeb0)

struct hkMemoryAllocator_141a5eeb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5eeb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5eeb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5eeb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5eeb0<Elem_141a5eeb0>;
}   // namespace f4m_141a5eeb0

// @f4 0x141a5ef10
// hkcdDynamicTree::DefaultTree48Storage::~DefaultTree48Storage
namespace f4m_141a5ef20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ef20)

struct hkMemoryAllocator_141a5ef20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ef20 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5ef20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5ef20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ef20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ef20<Elem_141a5ef20>;
}   // namespace f4m_141a5ef20

// @f4 0x141a5ef70
// hkcdDynamicTree::DefaultTreeInt16Storage::~DefaultTreeInt16Storage
namespace f4m_141a5ef80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ef80)

struct hkMemoryAllocator_141a5ef80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ef80 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ef80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ef80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ef80<Elem_141a5ef80>;
}   // namespace f4m_141a5ef80

// @f4 0x141a5efd0
// hkcdDynamicTree::DefaultTreePtrStorage::~DefaultTreePtrStorage
namespace f4m_141a5efe0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5efe0)

struct hkMemoryAllocator_141a5efe0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5efe0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5efe0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5efe0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5efe0<Elem_141a5efe0>;
}   // namespace f4m_141a5efe0

// @f4 0x141a5f030
// hkcdDynamicTree::DynamicStorageInt16::~DynamicStorageInt16
namespace f4m_141a5f040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f040)

struct hkMemoryAllocator_141a5f040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f040 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f040*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f040<Elem_141a5f040>;
}   // namespace f4m_141a5f040

// @f4 0x141a5f110
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::operator delete   hkcddynamictree.h:87
namespace f4m_141a5f120 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f120
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f120
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f120* threadData = (ThreadData_141a5f120*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f120*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f120

// @f4 0x141a5f150
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::operator delete   hkcddynamictree.h:87
namespace f4m_141a5f160 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f160
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f160
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_op_delete_2(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f160* threadData = (ThreadData_141a5f160*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f160*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f160

// @f4 0x141a5f190
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16>::operator delete   hkcddynamictree.h:87
namespace f4m_141a5f1a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f1a0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f1a0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_op_delete_3(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f1a0* threadData = (ThreadData_141a5f1a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f1a0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f1a0

// @f4 0x141a5f1d0
// hkcdDynamicTree::DefaultTree32Storage::operator delete   hkcddynamictree.h:529
namespace f4m_141a5f1e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f1e0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f1e0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTree32Storage_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f1e0* threadData = (ThreadData_141a5f1e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f1e0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f1e0

// @f4 0x141a5f210
// hkcdDynamicTree::DefaultTree48Storage::operator delete   hkcddynamictree.h:518
namespace f4m_141a5f220 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f220
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f220
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTree48Storage_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f220* threadData = (ThreadData_141a5f220*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f220*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f220

// @f4 0x141a5f250
// hkcdDynamicTree::DefaultTreeInt16Storage::operator delete   hkcddynamictree.h:540
namespace f4m_141a5f260 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f260
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f260
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTreeInt16Storage_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f260* threadData = (ThreadData_141a5f260*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f260*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f260

// @f4 0x141a5f290
// hkcdDynamicTree::DefaultTreePtrStorage::operator delete   hkcddynamictree.h:507
namespace f4m_141a5f2a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141a5f2a0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141a5f2a0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTreePtrStorage_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141a5f2a0* threadData = (ThreadData_141a5f2a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141a5f2a0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141a5f2a0

// @f4 0x141a5f2d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::`scalar deleting destructor'
namespace f4m_141a5f2e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a5f2e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f2e0

// @f4 0x141a5f350
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::`scalar deleting destructor'
namespace f4m_141a5f360 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdDynamicTree_Tree_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace f4m_141a5f360

// @f4 0x141a5f3d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16>::`scalar deleting destructor'
namespace f4m_141a5f3e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a5f3e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f3e0

// @f4 0x141a5f450
// hkcdDynamicTree::DefaultTree32Storage::`scalar deleting destructor'
namespace f4m_141a5f460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a5f460(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f460

// @f4 0x141a5f4d0
// hkcdDynamicTree::DefaultTree48Storage::`scalar deleting destructor'
namespace f4m_141a5f4e0 {
// src: PC_PDB_2019 0x141a5f4e0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];

class GlobalAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, unsigned int size);
};

class RouterAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    RouterAllocator* m_allocator;
};

class TreeElement {
public:
    char m_pad[0x30];
};

class ElementArray {
public:
    TreeElement* m_data;
    int m_size;
    int m_capacityAndFlags;

    void ClearAndDeallocate();
};

inline void ElementArray::ClearAndDeallocate() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        GlobalAllocator* allocator = reinterpret_cast<GlobalAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(m_data,
            (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(TreeElement)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

class Storage {
public:
    ElementArray m_nodes;
    char m_rest[0x18];
};

void* hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_destructor(Storage* self, unsigned int flags) {
    self->m_nodes.ClearAndDeallocate();
    if (flags & 1) {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(sizeof(Storage)));
    }
    return self;
}
}   // namespace f4m_141a5f4e0

// @f4 0x141a5f550
// hkcdDynamicTree::DefaultTreeInt16Storage::`scalar deleting destructor'
namespace f4m_141a5f560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a5f560(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f560

// @f4 0x141a5f5d0
// hkcdDynamicTree::DefaultTreePtrStorage::`scalar deleting destructor'
namespace f4m_141a5f5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a5f5e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141a5f5e0

// @f4 0x141a5f650
// hkArrayBase<hkcdDynamicTree::CodecInt16>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a5f660 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a5f660)

struct hkMemoryAllocator_141a5f660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a5f660 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141a5f660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a5f660& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a5f660<Elem_141a5f660>;
}   // namespace f4m_141a5f660

// @f4 0x141a5f6c0
// hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a5f6d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f6d0)

struct hkMemoryAllocator_141a5f6d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f6d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f6d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f6d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f6d0<Elem_141a5f6d0>;
}   // namespace f4m_141a5f6d0

// @f4 0x142ae76e0
// `dynamic initializer for 'hkcdDynamicTreeDefaultTree32StorageClass''   internalhkcddynamictreereflection.cpp:81
namespace f4m_142ae76f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTree32StorageClass_f;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree32Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree32Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTree32StorageClass_f, "hkcdDynamicTreeDefaultTree32Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class_f, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae76f0

// @f4 0x142ae7740
// `dynamic initializer for 'hkcdDynamicTreeDefaultTree48StorageClass''   internalhkcddynamictreereflection.cpp:131
namespace f4m_142ae7750 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTree48StorageClass_f;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree48Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree48Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTree48StorageClass_f, "hkcdDynamicTreeDefaultTree48Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class_f, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7750

// @f4 0x142ae77a0
// `dynamic initializer for 'hkcdDynamicTreeDefaultTreeInt16StorageClass''   internalhkcddynamictreereflection.cpp:181
namespace f4m_142ae77b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTreeInt16StorageClass_f;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreeInt16Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreeInt16Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTreeInt16StorageClass_f, "hkcdDynamicTreeDefaultTreeInt16Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class_f, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae77b0

// @f4 0x142ae7800
// `dynamic initializer for 'hkcdDynamicTreeDefaultTreePtrStorageClass''   internalhkcddynamictreereflection.cpp:231
namespace f4m_142ae7810 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTreePtrStorageClass_f;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreePtrStorage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreePtrStorage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTreePtrStorageClass_f, "hkcdDynamicTreeDefaultTreePtrStorage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass_f, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7810

// @f4 0x142ae7860
// `dynamic initializer for 'hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class''   internalhkcddynamictreereflection.cpp:290
namespace f4m_142ae7870 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class_f[];
extern const char DAT_142dfdf38[];
extern unsigned char hkcdDynamicTreeDynamicStorage16Class[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class_f, DAT_142dfdf38, hkcdDynamicTreeDynamicStorage16Class, 40,
                  0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7870

// @f4 0x142ae78d0
// `dynamic initializer for 'hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class''   internalhkcddynamictreereflection.cpp:345
namespace f4m_142ae78e0 {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class_f[];
extern unsigned char hkcdDynamicTreeDynamicStorage32Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class_f, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32", hkcdDynamicTreeDynamicStorage32Class, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae78e0

// @f4 0x142ae7940
// `dynamic initializer for 'hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class''   internalhkcddynamictreereflection.cpp:400
namespace f4m_142ae7950 {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class_f[];
extern unsigned char hkcdDynamicTreeDynamicStorageInt16Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class_f, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16", hkcdDynamicTreeDynamicStorageInt16Class, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7950

// @f4 0x142ae79b0
// `dynamic initializer for 'hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass''   internalhkcddynamictreereflection.cpp:455
namespace f4m_142ae79c0 {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass_f[];
extern unsigned char hkcdDynamicTreeDynamicStoragePtrClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass_f, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr", hkcdDynamicTreeDynamicStoragePtrClass, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae79c0
