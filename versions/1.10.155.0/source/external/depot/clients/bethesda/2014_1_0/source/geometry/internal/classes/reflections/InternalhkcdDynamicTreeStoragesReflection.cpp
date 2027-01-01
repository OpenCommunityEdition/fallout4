#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a82ae0
// hkcdDynamicTree::DynamicStoragePtr::staticClass   internalhkcddynamictreestoragesreflection.cpp:632
namespace f4m_141a82af0 {
extern unsigned char hkcdDynamicTreeDynamicStoragePtrClass_f[];

void* hkcdDynamicTree_DynamicStoragePtr_staticClass()
{
    return hkcdDynamicTreeDynamicStoragePtrClass_f;
}
}   // namespace f4m_141a82af0

// @f4 0x141a82af0
// hkcdDynamicTree::DynamicStorage32::staticClass   internalhkcddynamictreestoragesreflection.cpp:534
namespace f4m_141a82b00 {
extern unsigned char hkcdDynamicTreeDynamicStorage32Class_f[];

void* hkcdDynamicTree_DynamicStorage32_staticClass()
{
    return hkcdDynamicTreeDynamicStorage32Class_f;
}
}   // namespace f4m_141a82b00

// @f4 0x141a82b00
// hkcdDynamicTree::DynamicStorage16::staticClass   internalhkcddynamictreestoragesreflection.cpp:485
namespace f4m_141a82b10 {
extern unsigned char hkcdDynamicTreeDynamicStorage16Class_f[];

void* hkcdDynamicTree_DynamicStorage16_staticClass()
{
    return hkcdDynamicTreeDynamicStorage16Class_f;
}
}   // namespace f4m_141a82b10

// @f4 0x141a82b10
// hkcdDynamicTree::DynamicStorageInt16::staticClass   internalhkcddynamictreestoragesreflection.cpp:583
namespace f4m_141a82b20 {
extern unsigned char hkcdDynamicTreeDynamicStorageInt16Class_f[];

void* hkcdDynamicTree_DynamicStorageInt16_staticClass()
{
    return hkcdDynamicTreeDynamicStorageInt16Class_f;
}
}   // namespace f4m_141a82b20

// @f4 0x141a82b20
// finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32   internalhkcddynamictreestoragesreflection.cpp:80
namespace f4m_141a82b30 {
void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32_f()
{
}
}   // namespace f4m_141a82b30

// @f4 0x141a82b30
// cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32   internalhkcddynamictreestoragesreflection.cpp:86
namespace f4m_141a82b40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82b40)

struct hkMemoryAllocator_141a82b40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82b40 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a82b40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82b40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82b40<Elem_141a82b40>;
}   // namespace f4m_141a82b40

// @f4 0x141a82ba0
// finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16   internalhkcddynamictreestoragesreflection.cpp:130
namespace f4m_141a82bb0 {
void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16_f()
{
}
}   // namespace f4m_141a82bb0

// @f4 0x141a82bb0
// cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16   internalhkcddynamictreestoragesreflection.cpp:136
namespace f4m_141a82bc0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82bc0)

struct hkMemoryAllocator_141a82bc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82bc0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a82bc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82bc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82bc0<Elem_141a82bc0>;
}   // namespace f4m_141a82bc0

// @f4 0x141a82c20
// finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint   internalhkcddynamictreestoragesreflection.cpp:180
namespace f4m_141a82c30 {
// Reflection storage wrapper whose load-finish hook has no reflection data of
// its own, so the virtual function body is empty.
class hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint();
};

// src: PC_PDB_2019 0x141a82c30
void hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint::finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint() {}
}   // namespace f4m_141a82c30

// @f4 0x141a82c30
// cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint   internalhkcddynamictreestoragesreflection.cpp:186
namespace f4m_141a82c40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82c40)

struct hkMemoryAllocator_141a82c40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82c40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a82c40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a82c40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82c40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82c40<Elem_141a82c40>;
}   // namespace f4m_141a82c40

// @f4 0x141a82ca0
// finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong   internalhkcddynamictreestoragesreflection.cpp:230
namespace f4m_141a82cb0 {
// Reflection base object whose load-completion hook needs no work.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong();
};

// src: PC_PDB_2019 0x141a82cb0
void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong() {}
}   // namespace f4m_141a82cb0

// @f4 0x141a82cb0
// cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong   internalhkcddynamictreestoragesreflection.cpp:236
namespace f4m_141a82cc0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82cc0)

struct hkMemoryAllocator_141a82cc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82cc0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a82cc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82cc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82cc0<Elem_141a82cc0>;
}   // namespace f4m_141a82cc0

// @f4 0x141a82d20
// finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32   internalhkcddynamictreestoragesreflection.cpp:284
namespace f4m_141a82d30 {
// src: PC_PDB_2019 0x141a82d30
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32(void* p, bool finishing)
{
    (void)p;
    (void)finishing;
}
}   // namespace f4m_141a82d30

// @f4 0x141a82d30
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32   internalhkcddynamictreestoragesreflection.cpp:290
namespace f4m_141a82d40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82d40)

struct hkMemoryAllocator_141a82d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82d40 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a82d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82d40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82d40<Elem_141a82d40>;
}   // namespace f4m_141a82d40

// @f4 0x141a82da0
// finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16   internalhkcddynamictreestoragesreflection.cpp:337
namespace f4m_141a82db0 {
// src: PC_PDB_2019 0x141a82db0
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16();
};

void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16() {}
}   // namespace f4m_141a82db0

// @f4 0x141a82db0
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16   internalhkcddynamictreestoragesreflection.cpp:343
namespace f4m_141a82dc0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82dc0)

struct hkMemoryAllocator_141a82dc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82dc0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a82dc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82dc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82dc0<Elem_141a82dc0>;
}   // namespace f4m_141a82dc0

// @f4 0x141a82e20
// finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint   internalhkcddynamictreestoragesreflection.cpp:390
namespace f4m_141a82e30 {
// src: PC_PDB_2019 0x141a82e30
// Reflection finishing pass for the dynamic tree storage (anisotropic metric,
// raw uint codec): the storage needs no end-of-load work, so the hook is empty.
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint(void *p, bool finishing) { }
}   // namespace f4m_141a82e30

// @f4 0x141a82e30
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint   internalhkcddynamictreestoragesreflection.cpp:396
namespace f4m_141a82e40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82e40)

struct hkMemoryAllocator_141a82e40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82e40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a82e40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a82e40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82e40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82e40<Elem_141a82e40>;
}   // namespace f4m_141a82e40

// @f4 0x141a82ea0
// finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong   internalhkcddynamictreestoragesreflection.cpp:443
namespace f4m_141a82eb0 {
// src: PC_PDB_2019 0x141a82eb0
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong(void*, int) {}
}   // namespace f4m_141a82eb0

// @f4 0x141a82eb0
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong   internalhkcddynamictreestoragesreflection.cpp:449
namespace f4m_141a82ec0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82ec0)

struct hkMemoryAllocator_141a82ec0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82ec0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a82ec0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82ec0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82ec0<Elem_141a82ec0>;
}   // namespace f4m_141a82ec0

// @f4 0x141a82f20
// finishLoadedObjecthkcdDynamicTreeDynamicStorage16   internalhkcddynamictreestoragesreflection.cpp:492
namespace f4m_141a82f30 {
// src: PC_PDB_2019 0x141a82f30
void finishLoadedObjecthkcdDynamicTreeDynamicStorage16(void*, int) {}
}   // namespace f4m_141a82f30

// @f4 0x141a82f30
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage16   internalhkcddynamictreestoragesreflection.cpp:498
namespace f4m_141a82f40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82f40)

struct hkMemoryAllocator_141a82f40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82f40 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a82f40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82f40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82f40<Elem_141a82f40>;
}   // namespace f4m_141a82f40

// @f4 0x141a82fa0
// finishLoadedObjecthkcdDynamicTreeDynamicStorage32   internalhkcddynamictreestoragesreflection.cpp:541
namespace f4m_141a82fb0 {
// finishLoadedObject reflection hook for the dynamic-tree storage type.
// src: PC_PDB_2019 0x141a82fb0
void finishLoadedObjecthkcdDynamicTreeDynamicStorage32() {}
}   // namespace f4m_141a82fb0

// @f4 0x141a82fb0
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorage32   internalhkcddynamictreestoragesreflection.cpp:547
namespace f4m_141a82fc0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82fc0)

struct hkMemoryAllocator_141a82fc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a82fc0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a82fc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a82fc0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a82fc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a82fc0<Elem_141a82fc0>;
}   // namespace f4m_141a82fc0

// @f4 0x141a83020
// finishLoadedObjecthkcdDynamicTreeDynamicStorageInt16   internalhkcddynamictreestoragesreflection.cpp:590
namespace f4m_141a83030 {
// src: PC_PDB_2019 0x141a83030
class FinishLoadedObjectStorageReflector {
public:
	virtual void finishLoadedObjecthkcdDynamicTreeDynamicStorageInt16();
};

void FinishLoadedObjectStorageReflector::finishLoadedObjecthkcdDynamicTreeDynamicStorageInt16() {}
}   // namespace f4m_141a83030

// @f4 0x141a83030
// cleanupLoadedObjecthkcdDynamicTreeDynamicStorageInt16   internalhkcddynamictreestoragesreflection.cpp:596
namespace f4m_141a83040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83040)

struct hkMemoryAllocator_141a83040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a83040 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a83040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a83040*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a83040<Elem_141a83040>;
}   // namespace f4m_141a83040

// @f4 0x141a830a0
// finishLoadedObjecthkcdDynamicTreeDynamicStoragePtr   internalhkcddynamictreestoragesreflection.cpp:639
namespace f4m_141a830b0 {
void finishLoadedObjecthkcdDynamicTreeDynamicStoragePtr_f()
{
}
}   // namespace f4m_141a830b0

// @f4 0x141a830b0
// cleanupLoadedObjecthkcdDynamicTreeDynamicStoragePtr   internalhkcddynamictreestoragesreflection.cpp:645
namespace f4m_141a830c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a830c0)

struct hkMemoryAllocator_141a830c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a830c0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a830c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a830c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a830c0<Elem_141a830c0>;
}   // namespace f4m_141a830c0

// @f4 0x141a831d0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::operator delete   hkcddynamictreestorages.h:241
namespace f4m_141a831e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a831e0

// @f4 0x141a83210
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::operator delete   hkcddynamictreestorages.h:241
namespace f4m_141a83220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83220

// @f4 0x141a83250
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::operator delete   hkcddynamictreestorages.h:241
namespace f4m_141a83260 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83260

// @f4 0x141a83290
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::operator delete   hkcddynamictreestorages.h:241
namespace f4m_141a832a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_op_delete_4(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a832a0

// @f4 0x141a832d0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::operator delete   hkcddynamictreestorages.h:133
namespace f4m_141a832e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a832e0

// @f4 0x141a83310
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>::operator delete   hkcddynamictreestorages.h:133
namespace f4m_141a83320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83320

// @f4 0x141a83350
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::operator delete   hkcddynamictreestorages.h:133
namespace f4m_141a83360 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83360

// @f4 0x141a83390
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::operator delete   hkcddynamictreestorages.h:133
namespace f4m_141a833a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_op_delete_4(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a833a0

// @f4 0x141a833d0
// hkcdDynamicTree::DynamicStorage16::operator delete   hkcddynamictreestorages.h:268
namespace f4m_141a833e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage16_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a833e0

// @f4 0x141a83410
// hkcdDynamicTree::DynamicStorage32::operator delete   hkcddynamictreestorages.h:259
namespace f4m_141a83420 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage32_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83420

// @f4 0x141a83450
// hkcdDynamicTree::DynamicStorageInt16::operator delete   hkcddynamictreestorages.h:277
namespace f4m_141a83460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorageInt16_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a83460

// @f4 0x141a83490
// hkcdDynamicTree::DynamicStoragePtr::operator delete   hkcddynamictreestorages.h:250
namespace f4m_141a834a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStoragePtr_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a834a0

// @f4 0x141a834d0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::`scalar deleting destructor'
namespace f4m_141a834e0 {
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

hkArr* target_141a834e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a834e0

// @f4 0x141a83550
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::`scalar deleting destructor'
namespace f4m_141a83560 {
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

hkArr* target_141a83560(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83560

// @f4 0x141a835d0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::`scalar deleting destructor'
namespace f4m_141a835e0 {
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
    virtual void vf4(void*, int);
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
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_destructor(Object* apArg1, int apArg2)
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
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141a835e0

// @f4 0x141a83650
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::`scalar deleting destructor'
namespace f4m_141a83660 {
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

hkArr* target_141a83660(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83660

// @f4 0x141a836d0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::`scalar deleting destructor'
namespace f4m_141a836e0 {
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

hkArr* target_141a836e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a836e0

// @f4 0x141a83750
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>::`scalar deleting destructor'
namespace f4m_141a83760 {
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

hkArr* target_141a83760(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83760

// @f4 0x141a837d0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::`scalar deleting destructor'
namespace f4m_141a837e0 {
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::`scalar deleting destructor'  // src: PC_PDB_2019 0x141a837e0

// hkContainerHeapAllocator::s_alloc: the fifth vtable entry frees a block.
struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};
struct HeapAllocator
{
    AllocatorVTable* vtable;
};
extern HeapAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

// Havok memory-router allocator interface.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};
struct Allocator
{
    AllocatorVtable* vtable;
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> // src: PDB 1.10.155
struct DynamicStorage
{
    void* m_data;             // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c
    unsigned int m_firstFree; // 0x10
};

// Clears the node array, frees its storage, then frees the object itself when asked.
DynamicStorage* hkcdDynamicTree_DynamicStorage_scalar_deleting_destructor(DynamicStorage* self, unsigned int flags)
{
    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data,
            48 * (capacityAndFlags & 0x3fffffff));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = (int)0x80000000;

    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 24);
    }
    return self;
}
}   // namespace f4m_141a837e0

// @f4 0x141a83850
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::`scalar deleting destructor'
namespace f4m_141a83860 {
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

hkArr* target_141a83860(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83860

// @f4 0x141a838d0
// hkcdDynamicTree::DynamicStorage16::`scalar deleting destructor'
namespace f4m_141a838e0 {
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

hkArr* target_141a838e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a838e0

// @f4 0x141a83950
// hkcdDynamicTree::DynamicStorage32::`scalar deleting destructor'
namespace f4m_141a83960 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct DynamicStorage32;
struct Object2;
struct Object3;
struct Object4;

struct DynamicStorage32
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
    virtual void* vf2(DynamicStorage32*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141a83960 (hkcdDynamicTree::DynamicStorage32 scalar deleting destructor)
DynamicStorage32* DynamicStorage32_ScalarDeletingDestructor(DynamicStorage32* self, int flags)
{
    int value = self->mc;
    self->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(self->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    self->m0 = 0;
    self->mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83960

// @f4 0x141a839d0
// hkcdDynamicTree::DynamicStorageInt16::`scalar deleting destructor'
namespace f4m_141a839e0 {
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

hkArr* target_141a839e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a839e0

// @f4 0x141a83a50
// hkcdDynamicTree::DynamicStoragePtr::`scalar deleting destructor'
namespace f4m_141a83a60 {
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

hkArr* target_141a83a60(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141a83a60

// @f4 0x142ae87c0
// `dynamic initializer for 'hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class''   internalhkcddynamictreestoragesreflection.cpp:74
namespace f4m_142ae87d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class_f[];
extern const char DAT_142e00ea8[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class_f, DAT_142e00ea8, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class_f, 0x18,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae87d0

// @f4 0x142ae8820
// `dynamic initializer for 'hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class''   internalhkcddynamictreestoragesreflection.cpp:124
namespace f4m_142ae8830 {
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class_f[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Cla[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class_f, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Cla, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8830

// @f4 0x142ae8880
// `dynamic initializer for 'hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass''   internalhkcddynamictreestoragesreflection.cpp:174
namespace f4m_142ae8890 {
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass_f[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintC[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass_f, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintC, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8890

// @f4 0x142ae88e0
// `dynamic initializer for 'hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass''   internalhkcddynamictreestoragesreflection.cpp:224
namespace f4m_142ae88f0 {
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass_f[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass_f, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_f, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae88f0

// @f4 0x142ae8940
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class''   internalhkcddynamictreestoragesreflection.cpp:278
namespace f4m_142ae8950 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typen[];
extern unsigned char DAT_142e01100[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class_f[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void* registry, void* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32C()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class_f, DAT_142e01100, hkcdDynamicTreeAnisotropicMetricClass, 24,
                  0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typen, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8950

// @f4 0x142ae89b0
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class''   internalhkcddynamictreestoragesreflection.cpp:331
namespace f4m_142ae89c0 {
// Static initializer of the Havok class description for the 16-bit-codec anisotropic dynamic tree storage
// (24 bytes, two members, derived from the class at hkcdDynamicTreeAnisotropicMetricClass).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void hkClass_ctor(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t unk00;  // 00
};

extern hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Cla;
extern const hkClass hkcdDynamicTreeAnisotropicMetricClass;            // parent class
extern const hkClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_ty[2];   // declared members

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt()
{
	hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Cla.hkClass_ctor("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16",
	                            &hkcdDynamicTreeAnisotropicMetricClass, 0x18, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_ty, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae89c0

// @f4 0x142ae8a20
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass''   internalhkcddynamictreestoragesreflection.cpp:384
namespace f4m_142ae8a30 {
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_f[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintC[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRaw()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintC, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint", hkcdDynamicTreeAnisotropicMetricClass, 24, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_f, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8a30

// @f4 0x142ae8a90
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass''   internalhkcddynamictreestoragesreflection.cpp:437
namespace f4m_142ae8aa0 {
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_2[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_f[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRaw_2()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_f, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong", hkcdDynamicTreeAnisotropicMetricClass, 24, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_2, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8aa0

// @f4 0x142ae8b00
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage16Class''   internalhkcddynamictreestoragesreflection.cpp:482
namespace f4m_142ae8b10 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorage16Class_f;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage16()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorage16Class_f, "hkcdDynamicTreeDynamicStorage16", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class_f, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8b10

// @f4 0x142ae8b60
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorage32Class''   internalhkcddynamictreestoragesreflection.cpp:531
namespace f4m_142ae8b70 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorage32Class_f;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorage32Class_f, "hkcdDynamicTreeDynamicStorage32", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass_f, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8b70

// @f4 0x142ae8bc0
// `dynamic initializer for 'hkcdDynamicTreeDynamicStorageInt16Class''   internalhkcddynamictreestoragesreflection.cpp:580
namespace f4m_142ae8bd0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorageInt16Class_f;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorageInt16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorageInt16()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorageInt16Class_f, "hkcdDynamicTreeDynamicStorageInt16", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class_f, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8bd0

// @f4 0x142ae8c20
// `dynamic initializer for 'hkcdDynamicTreeDynamicStoragePtrClass''   internalhkcddynamictreestoragesreflection.cpp:629
namespace f4m_142ae8c30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hkcdDynamicTreeDynamicStoragePtrClass_f; // hkcdDynamicTreeDynamicStoragePtrClass
extern hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass_f; // its parent class

// src: STRING "hkcdDynamicTreeDynamicStoragePtr" (static construction of its reflection class)
void InitHkcdDynamicTreeDynamicStoragePtrClass()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStoragePtrClass_f, "hkcdDynamicTreeDynamicStoragePtr", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass_f, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                  0);
}
}   // namespace f4m_142ae8c30
