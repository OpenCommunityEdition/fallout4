#include "f4_common.h"
#include <cstdint>

// @f4 0x141e098e0
// hkArrayUtil::destruct<hknpVehicleInstance::WheelInfo>   hkarrayutil.inl:66
namespace f4m_141e098f0 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e098f0

// @f4 0x141e098f0
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e09900 {
struct Obj_141e09900
{
    void* hkArray_ctor();
};

void* Obj_141e09900::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e09900

// @f4 0x141e09900
// hkArrayBase<hknpVehicleInstance::WheelInfo>::hkArrayBase<hknpVehicleInstance::WheelInfo>   hkarray.h:291
namespace f4m_141e09910 {
struct Obj_141e09910
{
    void* hkArrayBase_ctor();
};

void* Obj_141e09910::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e09910

// @f4 0x141e09950
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::~hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e09960 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09960)

struct hkMemoryAllocator_141e09960 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09960 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09960 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09960() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09960*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09960<Elem_141e09960>;
}   // namespace f4m_141e09960

// @f4 0x141e099d0
// hknpVehicleInstance::operator delete   hknpvehicleinstance.h:128
namespace f4m_141e099e0 {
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

void hknpVehicleInstance_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e099e0

// @f4 0x141e09a80
// hkArrayBase<hknpVehicleInstance::WheelInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e09a90 {
// src: PC_PDB_2019 0x141e09a90

struct hkMemoryAllocator_141e09a90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e09a90 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e09a90(hkArrayBase_141e09a90* self, hkMemoryAllocator_141e09a90* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 192u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e09a90

// @f4 0x141e09ae0
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e09af0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09af0)

struct hkMemoryAllocator_141e09af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09af0 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09af0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09af0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09af0<Elem_141e09af0>;
}   // namespace f4m_141e09af0
