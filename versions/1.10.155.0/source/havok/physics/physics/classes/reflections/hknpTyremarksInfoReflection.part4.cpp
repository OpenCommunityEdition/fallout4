#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07230
// hkArrayUtil::destruct<hknpTyremarksWheel *>   hkarrayutil.inl:61
namespace f4m_141e07240 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e07240

// @f4 0x141e07240
// hkArrayUtil::destruct<hknpTyremarkPoint>   hkarrayutil.inl:66
namespace f4m_141e07250 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_2() {
}
}   // namespace f4m_141e07250

// @f4 0x141e07250
// hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>::hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e07260 {
struct Obj_141e07260
{
    void* hkArray_ctor();
};

void* Obj_141e07260::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e07260

// @f4 0x141e07260
// hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>::hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e07270 {
struct Obj_141e07270
{
    void* hkArray_ctor_2();
};

void* Obj_141e07270::hkArray_ctor_2()
{
    return this;
}
}   // namespace f4m_141e07270

// @f4 0x141e07270
// hkArrayBase<hknpTyremarksWheel *>::hkArrayBase<hknpTyremarksWheel *>   hkarray.h:291
namespace f4m_141e07280 {
// src: PC_PDB_2019 0x141e07280
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hknpTyremarkPoint {
public:
    hknpTyremarkPoint(class hkFinishLoadedObjectFlag);
};

hknpTyremarkPoint::hknpTyremarkPoint(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141e07280

// @f4 0x141e07280
// hkArrayBase<hknpTyremarkPoint>::hkArrayBase<hknpTyremarkPoint>   hkarray.h:291
namespace f4m_141e07290 {
struct Obj_141e07290
{
    void* hkArrayBase_ctor();
};

void* Obj_141e07290::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e07290

// @f4 0x141e072c0
// hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>::~hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e072d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e072d0)

struct hkMemoryAllocator_141e072d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e072d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141e072d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e072d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e072d0<Elem_141e072d0>;
}   // namespace f4m_141e072d0

// @f4 0x141e07320
// hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>::~hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e07330 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07330)

struct hkMemoryAllocator_141e07330 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07330 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141e07330 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07330*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07330<Elem_141e07330>;
}   // namespace f4m_141e07330

// @f4 0x141e07440
// hknpTyremarksInfo::operator delete   hknptyremarksinfo.h:97
namespace f4m_141e07450 {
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

void hknpTyremarksInfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07450

// @f4 0x141e07490
// hknpTyremarksWheel::operator delete   hknptyremarksinfo.h:58
namespace f4m_141e074a0 {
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

void hknpTyremarksWheel_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e074a0

// @f4 0x141e075f0
// hkArrayBase<hknpTyremarksWheel *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e07600 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e07600

// @f4 0x141e07650
// hkArrayBase<hknpTyremarkPoint>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e07660 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e07660)

struct hkMemoryAllocator_141e07660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e07660 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141e07660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e07660& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e07660<Elem_141e07660>;
}   // namespace f4m_141e07660

// @f4 0x141e076d0
// hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e076e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e076e0)

struct hkMemoryAllocator_141e076e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e076e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141e076e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e076e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e076e0<Elem_141e076e0>;
}   // namespace f4m_141e076e0

// @f4 0x141e07730
// hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e07740 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07740)

struct hkMemoryAllocator_141e07740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07740 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141e07740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07740*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07740<Elem_141e07740>;
}   // namespace f4m_141e07740
