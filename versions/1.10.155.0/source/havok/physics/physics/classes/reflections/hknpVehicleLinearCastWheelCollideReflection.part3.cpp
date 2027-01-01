#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09be0
// hkArrayUtil::destruct<hknpVehicleLinearCastWheelCollide::WheelState>   hkarrayutil.inl:66
namespace f4m_141e09bf0 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e09bf0

// @f4 0x141e09bf0
// hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>::hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e09c00 {
struct Obj_141e09c00
{
    void* hkArray_ctor();
};

void* Obj_141e09c00::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e09c00

// @f4 0x141e09c00
// hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>   hkarray.h:291
namespace f4m_141e09c10 {
struct Obj_141e09c10
{
    void* hkArrayBase_ctor();
};

void* Obj_141e09c10::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e09c10

// @f4 0x141e09c10
// hkEnum<enum hknpVehicleWheelCollide::WheelCollideType,unsigned char>::hkEnum<enum hknpVehicleWheelCollide::WheelCollideType,unsigned char>   hkbasetypes.h:749
namespace f4m_141e09c20 {
struct Obj_141e09c20
{
    void* hkEnum_ctor();
};

void* Obj_141e09c20::hkEnum_ctor()
{
    return this;
}
}   // namespace f4m_141e09c20

// @f4 0x141e09c70
// hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>::~hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e09c80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09c80)

struct hkMemoryAllocator_141e09c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09c80 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141e09c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09c80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09c80<Elem_141e09c80>;
}   // namespace f4m_141e09c80

// @f4 0x141e09d00
// hknpVehicleLinearCastWheelCollide::operator delete   hknpvehiclelinearcastwheelcollide.h:43
namespace f4m_141e09d10 {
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

void hknpVehicleLinearCastWheelCollide_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09d10

// @f4 0x141e09d50
// hknpVehicleWheelCollide::operator delete   hknpvehiclewheelcollide.h:70
namespace f4m_141e09d60 {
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

void hknpVehicleWheelCollide_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09d60

// @f4 0x141e09e70
// hkArrayBase<hknpVehicleLinearCastWheelCollide::WheelState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e09e80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e09e80)

struct hkMemoryAllocator_141e09e80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e09e80 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_141e09e80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e09e80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e09e80<Elem_141e09e80>;
}   // namespace f4m_141e09e80

// @f4 0x141e09ee0
// hkArray<hknpVehicleLinearCastWheelCollide::WheelState,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e09ef0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09ef0)

struct hkMemoryAllocator_141e09ef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09ef0 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141e09ef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09ef0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09ef0<Elem_141e09ef0>;
}   // namespace f4m_141e09ef0

// @f4 0x141e09f50
// hknpVehicleWheelCollide::wheelCollideCallback   hknpvehiclewheelcollide.h:113
namespace f4m_141e09f60 {
// Empty stub: returns immediately without touching any state.
void hknpVehicleWheelCollide_wheelCollideCallback() {
}
}   // namespace f4m_141e09f60
