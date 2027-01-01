#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08de0
// cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters   hknpvehicledefaultsuspensionreflection.cpp:69
namespace f4m_141e08df0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters_f() {
}
}   // namespace f4m_141e08df0

// @f4 0x141e08df0
// finishLoadedObjecthknpVehicleDefaultSuspension   hknpvehicledefaultsuspensionreflection.cpp:117
namespace f4m_141e08e00 {
extern uint8_t DAT_142e94640;

void finishLoadedObjecthknpVehicleDefaultSuspension_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94640;
    }
}
}   // namespace f4m_141e08e00

// @f4 0x141e08e10
// cleanupLoadedObjecthknpVehicleDefaultSuspension   hknpvehicledefaultsuspensionreflection.cpp:123
namespace f4m_141e08e20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultSuspension_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08e20

// @f4 0x141e08e20
// getVtablehknpVehicleDefaultSuspension   hknpvehicledefaultsuspensionreflection.cpp:127
namespace f4m_141e08e30 {
extern unsigned char DAT_142e94640[];

void* getVtablehknpVehicleDefaultSuspension_f()
{
    return DAT_142e94640;
}
}   // namespace f4m_141e08e30

// @f4 0x141e08e30
// hkArrayUtil::destruct<hknpVehicleSuspension::SuspensionWheelParameters>   hkarrayutil.inl:66
namespace f4m_141e08e40 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e08e40

// @f4 0x141e08e40
// hkArrayUtil::destruct<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>   hkarrayutil.inl:66
namespace f4m_141e08e50 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_2() {
}
}   // namespace f4m_141e08e50

// @f4 0x141e08e50
// hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>::hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e08e60 {
struct Obj_141e08e60
{
    void* hkArray_ctor();
};

void* Obj_141e08e60::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e08e60

// @f4 0x141e08e60
// hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAllocator>::hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e08e70 {
struct Obj_141e08e70
{
    void* hkArray_ctor_2();
};

void* Obj_141e08e70::hkArray_ctor_2()
{
    return this;
}
}   // namespace f4m_141e08e70

// @f4 0x141e08e70
// hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>   hkarray.h:291
namespace f4m_141e08e80 {
struct Obj_141e08e80
{
    void* hkArrayBase_ctor();
};

void* Obj_141e08e80::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e08e80

// @f4 0x141e08e80
// hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>   hkarray.h:291
namespace f4m_141e08e90 {
struct Obj_141e08e90
{
    void* hkArrayBase_ctor_2();
};

void* Obj_141e08e90::hkArrayBase_ctor_2()
{
    return this;
}
}   // namespace f4m_141e08e90

// @f4 0x141e08e90
// hknpVehicleDefaultSuspension::hknpVehicleDefaultSuspension   hknpvehicledefaultsuspension.h:48
namespace f4m_141e08ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94640[];

Object* hknpVehicleDefaultSuspension_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94640;
    return apArg1;
}
}   // namespace f4m_141e08ea0

// @f4 0x141e08ea0
// hknpVehicleSuspension::hknpVehicleSuspension   hknpvehiclesuspension.h:53
namespace f4m_141e08eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94610[];

Object* hknpVehicleSuspension_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94610;
    return apArg1;
}
}   // namespace f4m_141e08eb0

// @f4 0x141e08eb0
// hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>::~hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e08ec0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08ec0)

struct hkMemoryAllocator_141e08ec0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e08ec0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141e08ec0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08ec0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08ec0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08ec0<Elem_141e08ec0>;
}   // namespace f4m_141e08ec0

// @f4 0x141e08f10
// hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAllocator>::~hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e08f20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08f20)

struct hkMemoryAllocator_141e08f20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e08f20 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08f20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08f20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08f20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08f20<Elem_141e08f20>;
}   // namespace f4m_141e08f20

// @f4 0x141e08f90
// hknpVehicleDefaultSuspension::~hknpVehicleDefaultSuspension
namespace f4m_141e08fa0 {
class Allocator;

class Allocator_141e08fa0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct BufferBlock_141e08fa0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct DoubleBuffer_141e08fa0 {
    const void* const* vtable;
    uint64_t unk08;
    BufferBlock_141e08fa0 blockA;
    BufferBlock_141e08fa0 blockB;
};

static void FreeBlock_141e08fa0(BufferBlock_141e08fa0* block, uint32_t itemSize)
{
    int32_t count = block->count;
    block->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * itemSize;
        Allocator_141e08fa0* allocator = reinterpret_cast<Allocator_141e08fa0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(block->data, bytes);
    }
    block->data = 0;
    block->count = static_cast<int32_t>(0x80000000u);
}

void hknpVehicleDefaultSuspension_dtor(DoubleBuffer_141e08fa0* object)
{
    FreeBlock_141e08fa0(&object->blockB, 12);
    FreeBlock_141e08fa0(&object->blockA, 48);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141e08fa0

// @f4 0x141e09030
// hknpVehicleSuspension::~hknpVehicleSuspension
namespace f4m_141e09040 {
class Allocator;

class Allocator_141e09040 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct EntryBuffer_141e09040 {
    uint8_t unk00[16];
};

struct BufferEntry_141e09040 {
    const void* const* vtable;
    uint64_t unk08;
    EntryBuffer_141e09040* entries;
    uint32_t unk18;
    int32_t count;
};

void hknpVehicleSuspension_dtor(BufferEntry_141e09040* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141e09040* allocator = reinterpret_cast<Allocator_141e09040*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141e09040

// @f4 0x141e090a0
// hknpVehicleDefaultSuspension::operator delete   hknpvehicledefaultsuspension.h:41
namespace f4m_141e090b0 {
// src: PC_PDB_2019 0x141e090b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hknpVehicleDefaultSuspension
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hknpVehicleDefaultSuspension::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hknpVehicleDefaultSuspension*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace f4m_141e090b0

// @f4 0x141e090f0
// hknpVehicleSuspension::operator delete   hknpvehiclesuspension.h:46
namespace f4m_141e09100 {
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

void hknpVehicleSuspension_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09100

// @f4 0x141e09140
// hknpVehicleDefaultSuspension::`scalar deleting destructor'
namespace f4m_141e09150 {
// hknpVehicleDefaultSuspension::`scalar deleting destructor'  // src: PC_PDB_2019 0x141e09150

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpVehicleDefaultSuspension base layout  // src: PDB 1.10.155
struct hknpVehicleDefaultSuspension
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_dtor(hknpVehicleDefaultSuspension* self);  // hknpVehicleDefaultSuspension::~hknpVehicleDefaultSuspension  // src: PDB 1.10.155

// Calls the destructor, then frees the object's storage when the flags ask for it.
hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_scalar_deleting_destructor(hknpVehicleDefaultSuspension* self, unsigned int flags)
{
    hknpVehicleDefaultSuspension_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x30;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141e09150

// @f4 0x141e09240
// hkArrayBase<hknpVehicleSuspension::SuspensionWheelParameters>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e09250 {
// src: PC_PDB_2019 0x141e09250

struct hkMemoryAllocator_141e09250 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e09250 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e09250(hkArrayBase_141e09250* self, hkMemoryAllocator_141e09250* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e09250

// @f4 0x141e09290
// hkArrayBase<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e092a0 {
// src: PC_PDB_2019 0x141e092a0

struct hkMemoryAllocator_141e092a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e092a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e092a0(hkArrayBase_141e092a0* self, hkMemoryAllocator_141e092a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e092a0

// @f4 0x141e09300
// hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e09310 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09310)

struct hkMemoryAllocator_141e09310 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09310 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141e09310 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09310() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09310*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09310<Elem_141e09310>;
}   // namespace f4m_141e09310

// @f4 0x141e09360
// hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e09370 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09370)

struct hkMemoryAllocator_141e09370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09370 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e09370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09370() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09370*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09370<Elem_141e09370>;
}   // namespace f4m_141e09370

// @f4 0x142b128b0
// `dynamic initializer for 'hknpVehicleDefaultSuspensionClass''   hknpvehicledefaultsuspensionreflection.cpp:107
namespace f4m_142b128c0 {
extern unsigned char hknpVehicleDefaultSuspensionClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionClass_f[];
extern unsigned char hknpVehicleSuspensionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionClass_f, "hknpVehicleDefaultSuspension", hknpVehicleSuspensionClass, 48, 0, 0, 0, 0, hknpVehicleDefaultSuspensionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b128c0

// @f4 0x142b12920
// `dynamic initializer for 'hknpVehicleDefaultSuspensionTypeInfo''   hknpvehicledefaultsuspensionreflection.cpp:149
namespace f4m_142b12930 {
void finishLoadedObjecthknpVehicleDefaultSuspension_f(void* object);
void cleanupLoadedObjecthknpVehicleDefaultSuspension_f(void* object);
void* getVtablehknpVehicleDefaultSuspension_f();

struct TypeInfo_142b12930
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b12930 hknpVehicleDefaultSuspensionTypeInfo_f;

// Registers the Havok type info for hknpVehicleDefaultSuspension (src: STRING "hknpVehicleDefaultSuspension").
void init_hknpVehicleDefaultSuspensionTypeInfo()
{
    void* classInfo = getVtablehknpVehicleDefaultSuspension_f();
    hknpVehicleDefaultSuspensionTypeInfo_f.name = "hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo_f.scopedName = "!hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo_f.finishLoaded = finishLoadedObjecthknpVehicleDefaultSuspension_f;
    hknpVehicleDefaultSuspensionTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthknpVehicleDefaultSuspension_f;
    hknpVehicleDefaultSuspensionTypeInfo_f.classInfo = classInfo;
    hknpVehicleDefaultSuspensionTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142b12930

// @f4 0x142b12980
// `dynamic initializer for 'hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass''   hknpvehicledefaultsuspensionreflection.cpp:59
namespace f4m_142b12990 {
extern unsigned char hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_f, "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12990
