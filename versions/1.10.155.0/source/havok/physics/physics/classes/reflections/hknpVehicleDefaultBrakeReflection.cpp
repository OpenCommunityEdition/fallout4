#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e082e0
// cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties   hknpvehicledefaultbrakereflection.cpp:69
namespace f4m_141e082f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties_f() {
}
}   // namespace f4m_141e082f0

// @f4 0x141e082f0
// finishLoadedObjecthknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:118
namespace f4m_141e08300 {
extern uint8_t DAT_142e934a0;

void finishLoadedObjecthknpVehicleDefaultBrake_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e934a0;
    }
}
}   // namespace f4m_141e08300

// @f4 0x141e08310
// cleanupLoadedObjecthknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:124
namespace f4m_141e08320 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultBrake_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08320

// @f4 0x141e08320
// getVtablehknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:128
namespace f4m_141e08330 {
extern unsigned char DAT_142e934a0[];

void* getVtablehknpVehicleDefaultBrake_f()
{
    return DAT_142e934a0;
}
}   // namespace f4m_141e08330

// @f4 0x141e08330
// hkArrayUtil::destruct<hknpVehicleDefaultBrake::WheelBrakingProperties>   hkarrayutil.inl:66
namespace f4m_141e08340 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e08340

// @f4 0x141e08340
// hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>::hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e08350 {
struct Obj_141e08350
{
    void* hkArray_ctor();
};

void* Obj_141e08350::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e08350

// @f4 0x141e08350
// hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>   hkarray.h:291
namespace f4m_141e08360 {
struct Obj_141e08360
{
    void* hkArrayBase_ctor();
};

void* Obj_141e08360::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e08360

// @f4 0x141e08360
// hknpVehicleBrake::hknpVehicleBrake   hknpvehiclebrake.h:48
namespace f4m_141e08370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93470[];

Object* hknpVehicleBrake_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93470;
    return apArg1;
}
}   // namespace f4m_141e08370

// @f4 0x141e08370
// hknpVehicleDefaultBrake::hknpVehicleDefaultBrake   hknpvehicledefaultbrake.h:53
namespace f4m_141e08380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e934a0[];

Object* hknpVehicleDefaultBrake_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e934a0;
    return apArg1;
}
}   // namespace f4m_141e08380

// @f4 0x141e08380
// hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>::~hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e08390 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08390)

struct hkMemoryAllocator_141e08390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e08390 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08390() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08390*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08390<Elem_141e08390>;
}   // namespace f4m_141e08390

// @f4 0x141e08400
// hknpVehicleDefaultBrake::~hknpVehicleDefaultBrake
namespace f4m_141e08410 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpVehicleDefaultBrake_dtor(Object* apArg1)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08410

// @f4 0x141e08470
// hknpVehicleBrake::operator delete   hknpvehiclebrake.h:44
namespace f4m_141e08480 {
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

void hknpVehicleBrake_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08480

// @f4 0x141e084c0
// hknpVehicleDefaultBrake::operator delete   hknpvehicledefaultbrake.h:46
namespace f4m_141e084d0 {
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

void hknpVehicleDefaultBrake_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e084d0

// @f4 0x141e08510
// hknpVehicleBrake::`scalar deleting destructor'
namespace f4m_141e08520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141e08520(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08520

// @f4 0x141e08610
// hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e08620 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* ptr, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* ptr, int numBytes);
};

namespace hknpVehicleDefaultBrake
{
struct WheelBrakingProperties;
}

template <class T> class hkArrayBase
{
public:
    T* m_data;                // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141e08620
template <>
void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 12);
    }
    m_data = nullptr;
    m_capacityAndFlags = (int)0x80000000u;
}
}   // namespace f4m_141e08620

// @f4 0x141e08670
// hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e08680 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08680)

struct hkMemoryAllocator_141e08680 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e08680 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_141e08680 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e08680() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e08680*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e08680<Elem_141e08680>;
}   // namespace f4m_141e08680

// @f4 0x142b120f0
// `dynamic initializer for 'hknpVehicleDefaultBrakeClass''   hknpvehicledefaultbrakereflection.cpp:108
namespace f4m_142b12100 {
extern unsigned char hknpVehicleDefaultBrakeClass_Members[];
extern unsigned char hknpVehicleBrakeClass[];
extern unsigned char hknpVehicleDefaultBrakeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeClass_f, "hknpVehicleDefaultBrake", hknpVehicleBrakeClass, 40, 0, 0, 0, 0, hknpVehicleDefaultBrakeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12100

// @f4 0x142b12160
// `dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo''   hknpvehicledefaultbrakereflection.cpp:150
namespace f4m_142b12170 {
// Reflection type info record of the Havok brake class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hknpVehicleDefaultBrakeTypeInfo_f;
extern const char DAT_142e93530[];  // "hknpVehicleDefaultBrake"
extern const char DAT_142e93548[];  // "!hknpVehicleDefaultBrake"

void** getVtablehknpVehicleDefaultBrake_f();          // getVtablehknpVehicleDefaultBrake
void finishLoadedObjecthknpVehicleDefaultBrake_f(void*, int);  // finishLoadedObjecthknpVehicleDefaultBrake
void cleanupLoadedObjecthknpVehicleDefaultBrake_f(void*);       // cleanupLoadedObjecthknpVehicleDefaultBrake

// dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo'  // src: PDB 1.10.155
void init_hknpVehicleDefaultBrakeTypeInfo()
{
    void** vtable = getVtablehknpVehicleDefaultBrake_f();
    hknpVehicleDefaultBrakeTypeInfo_f.m_typeName = DAT_142e93530;
    hknpVehicleDefaultBrakeTypeInfo_f.m_size = 40;  // sizeof(hknpVehicleDefaultBrake)
    hknpVehicleDefaultBrakeTypeInfo_f.m_scopedName = DAT_142e93548;
    hknpVehicleDefaultBrakeTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultBrake_f;
    hknpVehicleDefaultBrakeTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultBrake_f;
    hknpVehicleDefaultBrakeTypeInfo_f.m_vtable = vtable;
}
}   // namespace f4m_142b12170

// @f4 0x142b121c0
// `dynamic initializer for 'hknpVehicleDefaultBrakeWheelBrakingPropertiesClass''   hknpvehicledefaultbrakereflection.cpp:59
namespace f4m_142b121d0 {
extern unsigned char hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members[];
extern unsigned char hknpVehicleDefaultBrakeWheelBrakingPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeWheelBrakingPropertiesClass_f, "hknpVehicleDefaultBrakeWheelBrakingProperties", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b121d0
