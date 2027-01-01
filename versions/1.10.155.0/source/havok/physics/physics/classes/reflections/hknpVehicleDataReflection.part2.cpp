#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07840
// hkArrayUtil::destruct<hknpVehicleData::WheelComponentParams>   hkarrayutil.inl:66
namespace f4m_141e07850 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_2() {
}
}   // namespace f4m_141e07850

// @f4 0x141e07860
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e07870 {
struct Obj_141e07870
{
    void* hkArray_ctor_2();
};

void* Obj_141e07870::hkArray_ctor_2()
{
    return this;
}
}   // namespace f4m_141e07870

// @f4 0x141e07880
// hkArrayBase<hknpVehicleData::WheelComponentParams>::hkArrayBase<hknpVehicleData::WheelComponentParams>   hkarray.h:291
namespace f4m_141e07890 {
struct Obj_141e07890
{
    void* hkArrayBase_ctor_2();
};

void* Obj_141e07890::hkArrayBase_ctor_2()
{
    return this;
}
}   // namespace f4m_141e07890

// @f4 0x141e07910
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::~hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e07920 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07920)

struct hkMemoryAllocator_141e07920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07920 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07920() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07920*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07920<Elem_141e07920>;
}   // namespace f4m_141e07920

// @f4 0x141e07a60
// hknpVehicleData::operator delete   hknpvehicledata.h:75
namespace f4m_141e07a70 {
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

void hknpVehicleData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07a70

// @f4 0x141e07b70
// hkArrayBase<hknpVehicleData::WheelComponentParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e07b80 {
class Allocator_141e07b80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_141e07b80 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(Buffer_141e07b80* buffer, Allocator_141e07b80* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_141e07b80

// @f4 0x141e07c40
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e07c50 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07c50)

struct hkMemoryAllocator_141e07c50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07c50 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07c50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07c50() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07c50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07c50<Elem_141e07c50>;
}   // namespace f4m_141e07c50
