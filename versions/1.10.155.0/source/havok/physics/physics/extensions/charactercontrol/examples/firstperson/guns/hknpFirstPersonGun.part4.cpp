#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141f8c150
// hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>::~hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f8c160 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c160)

struct hkMemoryAllocator_141f8c160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f8c160 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c160*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c160<Elem_141f8c160>;
}   // namespace f4m_141f8c160

// @f4 0x141f8c1c0
// hknpFirstPersonGun::operator delete   hknpfirstpersongun.h:51
namespace f4m_141f8c1d0 {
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

void hknpFirstPersonGun_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f8c1d0

// @f4 0x141f8c270
// hkArrayBase<hknpFirstPersonGunBulletListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f8c280 {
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
}   // namespace f4m_141f8c280

// @f4 0x141f8c2e0
// hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f8c2f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c2f0)

struct hkMemoryAllocator_141f8c2f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f8c2f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c2f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c2f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c2f0<Elem_141f8c2f0>;
}   // namespace f4m_141f8c2f0

// @f4 0x141f8c340
// hknpFirstPersonGun::fireGun   hknpfirstpersongun.h:97
namespace f4m_141f8c350 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_fireGun() {
}
}   // namespace f4m_141f8c350

// @f4 0x141f8c350
// hkArrayBase<hknpFirstPersonGunBulletListener *>::getCapacity   hkarray.inl:47
namespace f4m_141f8c360 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141f8c360

// @f4 0x141f8c360
// hknpFirstPersonGun::reset   hknpfirstpersongun.h:108
namespace f4m_141f8c370 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_reset() {
}
}   // namespace f4m_141f8c370
