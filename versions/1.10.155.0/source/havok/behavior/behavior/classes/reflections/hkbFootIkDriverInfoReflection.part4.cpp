#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b40e0
// hkArrayUtil::destruct<hkbFootIkDriverInfo::Leg>   hkarrayutil.inl:66
namespace f4m_1419b40f0 {
namespace hkbFootIkDriverInfo {
// src: PC_PDB_2019 (hkbFootIkDriverInfo::Leg), 80 bytes
struct Leg {
    uint8_t m_data[80];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419b40f0
template void hkArrayUtil::destruct<hkbFootIkDriverInfo::Leg>(hkbFootIkDriverInfo::Leg* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419b40f0

// @f4 0x1419b40f0
// hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>::hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1419b4100 {
// src: PC_PDB_2019 0x1419b4100  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_1419b4100

// @f4 0x1419b4100
// hkArrayBase<hkbFootIkDriverInfo::Leg>::hkArrayBase<hkbFootIkDriverInfo::Leg>   hkarray.h:291
namespace f4m_1419b4110 {
// src: PC_PDB_2019 0x1419b4110  hkArrayBase<hkbFootIkDriverInfo::Leg>::hkArrayBase<hkbFootIkDriverInfo::Leg>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_1419b4110

// @f4 0x1419b4130
// hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>::~hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419b4140 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4140)

struct hkMemoryAllocator_1419b4140 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419b4140 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1419b4140 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419b4140() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419b4140*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419b4140<Elem_1419b4140>;
}   // namespace f4m_1419b4140

// @f4 0x1419b41a0
// hkbFootIkDriverInfo::~hkbFootIkDriverInfo
namespace f4m_1419b41b0 {
class Object_1419b41b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1419b41b0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct Object2_1419b41b0 {
    uint8_t unk00[80];
};

struct Object3_1419b41b0 {
    const void* const* vtable;
    uint64_t unk08;
    Object2_1419b41b0* entries;
    uint32_t unk18;
    int32_t count;
};

void hkbFootIkDriverInfo_dtor(Object3_1419b41b0* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 80;
        Object_1419b41b0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419b41b0

// @f4 0x1419b4220
// hkbFootIkDriverInfo::operator delete   hkbfootikdriverinfo.h:23
namespace f4m_1419b4230 {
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

void hkbFootIkDriverInfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b4230

// @f4 0x1419b4310
// hkArrayBase<hkbFootIkDriverInfo::Leg>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b4320 {
// src: PC_PDB_2019 0x1419b4320

struct hkMemoryAllocator_1419b4320 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1419b4320 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1419b4320(hkArrayBase_1419b4320* self, hkMemoryAllocator_1419b4320* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1419b4320

// @f4 0x1419b4370
// hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b4380 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4380)

struct hkMemoryAllocator_1419b4380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419b4380 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1419b4380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419b4380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419b4380*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419b4380<Elem_1419b4380>;
}   // namespace f4m_1419b4380
