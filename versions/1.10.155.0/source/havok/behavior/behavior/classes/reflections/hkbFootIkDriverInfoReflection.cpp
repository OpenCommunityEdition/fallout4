#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4060
// hkbFootIkDriverInfo::staticClass   hkbfootikdriverinforeflection.cpp:529
namespace f4m_1419b4070 {
extern unsigned char hkbFootIkDriverInfoClass_f[];

void* hkbFootIkDriverInfo_staticClass()
{
    return hkbFootIkDriverInfoClass_f;
}
}   // namespace f4m_1419b4070

// @f4 0x1419b4070
// hkbFootIkDriverInfo::Leg::staticClass   hkbfootikdriverinforeflection.cpp:286
namespace f4m_1419b4080 {
extern unsigned char hkbFootIkDriverInfoLegClass_f[];

void* hkbFootIkDriverInfo_Leg_staticClass()
{
    return hkbFootIkDriverInfoLegClass_f;
}
}   // namespace f4m_1419b4080

// @f4 0x1419b4080
// finishLoadedObjecthkbFootIkDriverInfoLeg   hkbfootikdriverinforeflection.cpp:293
namespace f4m_1419b4090 {
// Nothing to unload for a foot-IK driver info leg.  The generated cleanup name
// is shared with 0x1419b40a0, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419b4090
extern "C" void finishLoadedObjecthkbFootIkDriverInfoLeg_f()
{
}
}   // namespace f4m_1419b4090

// @f4 0x1419b4090
// cleanupLoadedObjecthkbFootIkDriverInfoLeg   hkbfootikdriverinforeflection.cpp:299
namespace f4m_1419b40a0 {
// Nothing to unload for a foot-IK driver info leg (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419b40a0
extern "C" void cleanupLoadedObjecthkbFootIkDriverInfoLeg_f()
{
}
}   // namespace f4m_1419b40a0

// @f4 0x1419b40a0
// finishLoadedObjecthkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:536
namespace f4m_1419b40b0 {
extern uint8_t DAT_142de6f28;

void finishLoadedObjecthkbFootIkDriverInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de6f28;
    }
}
}   // namespace f4m_1419b40b0

// @f4 0x1419b40c0
// cleanupLoadedObjecthkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:542
namespace f4m_1419b40d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkDriverInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b40d0

// @f4 0x1419b40d0
// getVtablehkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:546
namespace f4m_1419b40e0 {
extern unsigned char DAT_142de6f28[];

void* getVtablehkbFootIkDriverInfo_f()
{
    return DAT_142de6f28;
}
}   // namespace f4m_1419b40e0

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

// @f4 0x1419b4110
// hkbFootIkDriverInfo::Leg::Leg   hkbfootikdriverinfo.h:135
namespace f4m_1419b4120 {
// src: PC_PDB_2019 0x1419b4120  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct hkbFootIkDriverInfo_Leg_ctor
{
    hkbFootIkDriverInfo_Leg_ctor();
};

hkbFootIkDriverInfo_Leg_ctor::hkbFootIkDriverInfo_Leg_ctor()
{
}
}   // namespace f4m_1419b4120

// @f4 0x1419b4120
// hkbFootIkDriverInfo::hkbFootIkDriverInfo   hkbfootikdriverinfo.h:211
namespace f4m_1419b4130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de6f28[];

Object* hkbFootIkDriverInfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de6f28;
    return apArg1;
}
}   // namespace f4m_1419b4130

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

// @f4 0x142ae5070
// `dynamic initializer for 'hkbFootIkDriverInfoClass''   hkbfootikdriverinforeflection.cpp:526
namespace f4m_142ae5080 {
extern const unsigned char hkbFootIkDriverInfoClass_Members[];
extern const unsigned char hkbFootIkDriverInfo_Default[];
extern const char DAT_142de6fa8[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbFootIkDriverInfoClass_f[];

void hkClass_ctor(
    void *result,
    const char *className,
    const void *parentClass,
    int objectSizeInBytes,
    const void *implementedInterfaces,
    int numImplementedInterfaces,
    const void *declaredEnums,
    int numDeclaredEnums,
    const void *declaredMembers,
    int numDeclaredMembers,
    const void *defaults,
    const void *attributes,
    uint32_t flags,
    uint32_t version);

void init_hkbFootIkDriverInfoClass(void)
{
    hkClass_ctor(
        hkbFootIkDriverInfoClass_f,
        DAT_142de6fa8,
        hkReferencedObjectClass_f,
        72,
        nullptr,
        0,
        nullptr,
        0,
        hkbFootIkDriverInfoClass_Members,
        13,
        hkbFootIkDriverInfo_Default,
        nullptr,
        0,
        1u);
}
}   // namespace f4m_142ae5080

// @f4 0x142ae50e0
// `dynamic initializer for 'hkbFootIkDriverInfoLegClass''   hkbfootikdriverinforeflection.cpp:283
namespace f4m_142ae50f0 {
extern unsigned char hkbFootIkDriverInfo_LegClass_Members[];
extern const char hkbFootIkDriverInfoLeg_Default[];
extern unsigned char hkbFootIkDriverInfoLegClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkDriverInfoLegClass()
{
    hkClass_ctor(hkbFootIkDriverInfoLegClass_f, "hkbFootIkDriverInfoLeg", 0, 80, 0, 0, 0, 0, hkbFootIkDriverInfo_LegClass_Members, 14, hkbFootIkDriverInfoLeg_Default, 0, 0, 1);
}
}   // namespace f4m_142ae50f0

// @f4 0x142ae5150
// `dynamic initializer for 'hkbFootIkDriverInfoTypeInfo''   hkbfootikdriverinforeflection.cpp:568
namespace f4m_142ae5160 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbFootIkDriverInfo_f();
void finishLoadedObjecthkbFootIkDriverInfo_f();
void cleanupLoadedObjecthkbFootIkDriverInfo_f();

extern const char* hkbFootIkDriverInfoTypeInfo_f;
extern const char* DAT_145b09268;
extern void (*DAT_145b09270)();
extern void (*DAT_145b09278)();
extern void* DAT_145b09280;
extern uint64_t DAT_145b09288;

void init_hkbFootIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbFootIkDriverInfo_f();
    DAT_145b09288 = 0x48;
    hkbFootIkDriverInfoTypeInfo_f = "hkbFootIkDriverInfo";
    DAT_145b09268 = "!hkbFootIkDriverInfo";
    DAT_145b09270 = finishLoadedObjecthkbFootIkDriverInfo_f;
    DAT_145b09278 = cleanupLoadedObjecthkbFootIkDriverInfo_f;
    DAT_145b09280 = parent;
}
}   // namespace f4m_142ae5160
