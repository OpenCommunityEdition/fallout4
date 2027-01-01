#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07160
// hknpTyremarkPoint::staticClass   hknptyremarksinforeflection.cpp:62
namespace f4m_141e07170 {
extern unsigned char hknpTyremarkPointClass_f[];

void* hknpTyremarkPoint_staticClass()
{
    return hknpTyremarkPointClass_f;
}
}   // namespace f4m_141e07170

// @f4 0x141e07170
// hknpTyremarksWheel::staticClass   hknptyremarksinforeflection.cpp:187
namespace f4m_141e07180 {
extern unsigned char hknpTyremarksWheelClass_f[];

void* hknpTyremarksWheel_staticClass()
{
    return hknpTyremarksWheelClass_f;
}
}   // namespace f4m_141e07180

// @f4 0x141e07180
// hknpTyremarksInfo::staticClass   hknptyremarksinforeflection.cpp:118
namespace f4m_141e07190 {
extern unsigned char hknpTyremarksInfoClass_f[];

void* hknpTyremarksInfo_staticClass()
{
    return hknpTyremarksInfoClass_f;
}
}   // namespace f4m_141e07190

// @f4 0x141e07190
// finishLoadedObjecthknpTyremarkPoint   hknptyremarksinforeflection.cpp:69
namespace f4m_141e071a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpTyremarkPoint_f() {
}
}   // namespace f4m_141e071a0

// @f4 0x141e071a0
// cleanupLoadedObjecthknpTyremarkPoint   hknptyremarksinforeflection.cpp:75
namespace f4m_141e071b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpTyremarkPoint_f() {
}
}   // namespace f4m_141e071b0

// @f4 0x141e071b0
// finishLoadedObjecthknpTyremarksInfo   hknptyremarksinforeflection.cpp:125
namespace f4m_141e071c0 {
extern uint8_t DAT_142e92598;

void finishLoadedObjecthknpTyremarksInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92598;
    }
}
}   // namespace f4m_141e071c0

// @f4 0x141e071d0
// cleanupLoadedObjecthknpTyremarksInfo   hknptyremarksinforeflection.cpp:131
namespace f4m_141e071e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e071e0

// @f4 0x141e071e0
// getVtablehknpTyremarksInfo   hknptyremarksinforeflection.cpp:135
namespace f4m_141e071f0 {
extern unsigned char DAT_142e92598[];

void* getVtablehknpTyremarksInfo_f()
{
    return DAT_142e92598;
}
}   // namespace f4m_141e071f0

// @f4 0x141e071f0
// finishLoadedObjecthknpTyremarksWheel   hknptyremarksinforeflection.cpp:194
namespace f4m_141e07200 {
extern uint8_t DAT_142e92570;

void finishLoadedObjecthknpTyremarksWheel_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92570;
    }
}
}   // namespace f4m_141e07200

// @f4 0x141e07210
// cleanupLoadedObjecthknpTyremarksWheel   hknptyremarksinforeflection.cpp:200
namespace f4m_141e07220 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksWheel_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07220

// @f4 0x141e07220
// getVtablehknpTyremarksWheel   hknptyremarksinforeflection.cpp:204
namespace f4m_141e07230 {
extern unsigned char DAT_142e92570[];

void* getVtablehknpTyremarksWheel_f()
{
    return DAT_142e92570;
}
}   // namespace f4m_141e07230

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

// @f4 0x141e07290
// hknpTyremarkPoint::hknpTyremarkPoint   hknptyremarksinfo.h:36
namespace f4m_141e072a0 {
struct Obj_141e072a0
{
    void* hknpTyremarkPoint_ctor();
};

void* Obj_141e072a0::hknpTyremarkPoint_ctor()
{
    return this;
}
}   // namespace f4m_141e072a0

// @f4 0x141e072a0
// hknpTyremarksInfo::hknpTyremarksInfo   hknptyremarksinfo.h:104
namespace f4m_141e072b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92598[];

Object* hknpTyremarksInfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92598;
    return apArg1;
}
}   // namespace f4m_141e072b0

// @f4 0x141e072b0
// hknpTyremarksWheel::hknpTyremarksWheel   hknptyremarksinfo.h:65
namespace f4m_141e072c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92570[];

Object* hknpTyremarksWheel_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    return apArg1;
}
}   // namespace f4m_141e072c0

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

// @f4 0x141e073a0
// hknpTyremarksWheel::~hknpTyremarksWheel   hknptyremarksinfo.h:68
namespace f4m_141e073b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e92570[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpTyremarksWheel_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    int value = (&apArg1->m24)[0];
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e073b0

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

// @f4 0x141e074e0
// hknpTyremarksInfo::`scalar deleting destructor'
namespace f4m_141e074f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpTyremarksInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e074f0(hkObj* self, uint32_t flags) {
    hknpTyremarksInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e074f0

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

// @f4 0x142b11b50
// `dynamic initializer for 'hknpTyremarkPointClass''   hknptyremarksinforeflection.cpp:59
namespace f4m_142b11b60 {
extern unsigned char hknpTyremarkPointClass_Members[];
extern unsigned char hknpTyremarkPointClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarkPointClass()
{
    hkClass_ctor(hknpTyremarkPointClass_f, "hknpTyremarkPoint", 0, 32, 0, 0, 0, 0, hknpTyremarkPointClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11b60

// @f4 0x142b11bb0
// `dynamic initializer for 'hknpTyremarksInfoClass''   hknptyremarksinforeflection.cpp:115
namespace f4m_142b11bc0 {
extern unsigned char hknpTyremarksInfoClass_Members[];
extern unsigned char hknpTyremarksInfoClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksInfoClass()
{
    hkClass_ctor(hknpTyremarksInfoClass_f, "hknpTyremarksInfo", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hknpTyremarksInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11bc0

// @f4 0x142b11c20
// `dynamic initializer for 'hknpTyremarksInfoTypeInfo''   hknptyremarksinforeflection.cpp:157
namespace f4m_142b11c30 {
extern uint64_t DAT_146575588;
extern const char* hknpTyremarksInfoTypeInfo_f;
extern void* DAT_146575580;
extern const char* DAT_146575568;
extern void (*DAT_146575570)();
extern void (*DAT_146575578)();

void* getVtablehknpTyremarksInfo_f();
void finishLoadedObjecthknpTyremarksInfo_f();
void cleanupLoadedObjecthknpTyremarksInfo_f();

// Fills a global class descriptor record.
void init_hknpTyremarksInfoTypeInfo()
{
    void* parent = getVtablehknpTyremarksInfo_f();
    DAT_146575588 = 0x28;
    hknpTyremarksInfoTypeInfo_f = "hknpTyremarksInfo";
    DAT_146575568 = "!hknpTyremarksInfo";
    DAT_146575570 = finishLoadedObjecthknpTyremarksInfo_f;
    DAT_146575578 = cleanupLoadedObjecthknpTyremarksInfo_f;
    DAT_146575580 = parent;
}
}   // namespace f4m_142b11c30

// @f4 0x142b11c80
// `dynamic initializer for 'hknpTyremarksWheelClass''   hknptyremarksinforeflection.cpp:184
namespace f4m_142b11c90 {
extern unsigned char hknpTyremarksWheelClass_Members[];
extern unsigned char hknpTyremarksWheelClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksWheelClass()
{
    hkClass_ctor(hknpTyremarksWheelClass_f, "hknpTyremarksWheel", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hknpTyremarksWheelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11c90

// @f4 0x142b11cf0
// `dynamic initializer for 'hknpTyremarksWheelTypeInfo''   hknptyremarksinforeflection.cpp:226
namespace f4m_142b11d00 {
extern uint64_t DAT_146575608;
extern const char* hknpTyremarksWheelTypeInfo_f;
extern void* DAT_146575600;
extern const char* DAT_1465755e8;
extern void (*DAT_1465755f0)();
extern void (*DAT_1465755f8)();

void* getVtablehknpTyremarksWheel_f();
void finishLoadedObjecthknpTyremarksWheel_f();
void cleanupLoadedObjecthknpTyremarksWheel_f();

// Fills a global class descriptor record.
void init_hknpTyremarksWheelTypeInfo()
{
    void* parent = getVtablehknpTyremarksWheel_f();
    DAT_146575608 = 0x28;
    hknpTyremarksWheelTypeInfo_f = "hknpTyremarksWheel";
    DAT_1465755e8 = "!hknpTyremarksWheel";
    DAT_1465755f0 = finishLoadedObjecthknpTyremarksWheel_f;
    DAT_1465755f8 = cleanupLoadedObjecthknpTyremarksWheel_f;
    DAT_146575600 = parent;
}
}   // namespace f4m_142b11d00
