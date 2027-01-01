#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e088f0
// finishLoadedObjecthknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:72
namespace f4m_141e08900 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93968;

void finishLoadedObjecthknpVehicleDefaultSteering_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93968;
    }
}
}   // namespace f4m_141e08900

// @f4 0x141e08910
// cleanupLoadedObjecthknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:78
namespace f4m_141e08920 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultSteering_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08920

// @f4 0x141e08920
// getVtablehknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:82
namespace f4m_141e08930 {
extern unsigned char DAT_142e93968[];

void* getVtablehknpVehicleDefaultSteering_f()
{
    return DAT_142e93968;
}
}   // namespace f4m_141e08930

// @f4 0x141e08930
// hknpVehicleDefaultSteering::hknpVehicleDefaultSteering   hknpvehicledefaultsteering.h:38
namespace f4m_141e08940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93968[];

Object* hknpVehicleDefaultSteering_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93968;
    return apArg1;
}
}   // namespace f4m_141e08940

// @f4 0x141e08940
// hknpVehicleSteering::hknpVehicleSteering   hknpvehiclesteering.h:45
namespace f4m_141e08950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93938[];

Object* hknpVehicleSteering_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93938;
    return apArg1;
}
}   // namespace f4m_141e08950

// @f4 0x141e08950
// hknpVehicleDefaultSteering::~hknpVehicleDefaultSteering
namespace f4m_141e08960 {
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
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpVehicleDefaultSteering_dtor(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, value & 0x3fffffff);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08960

// @f4 0x141e089d0
// hknpVehicleDefaultSteering::operator delete   hknpvehicledefaultsteering.h:31
namespace f4m_141e089e0 {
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

void hknpVehicleDefaultSteering_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e089e0

// @f4 0x141e08a20
// hknpVehicleSteering::operator delete   hknpvehiclesteering.h:41
namespace f4m_141e08a30 {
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

void hknpVehicleSteering_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08a30

// @f4 0x141e08b10
// hknpVehicleSteering::`scalar deleting destructor'
namespace f4m_141e08b20 {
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

hkObj* target_141e08b20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08b20

// @f4 0x142b122f0
// `dynamic initializer for 'hknpVehicleDefaultSteeringClass''   hknpvehicledefaultsteeringreflection.cpp:62
namespace f4m_142b12300 {
extern unsigned char hknpVehicleDefaultSteeringClass_Members[];
extern unsigned char hknpVehicleDefaultSteeringClass_f[];
extern unsigned char hknpVehicleSteeringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSteeringClass()
{
    hkClass_ctor(hknpVehicleDefaultSteeringClass_f, "hknpVehicleDefaultSteering", hknpVehicleSteeringClass, 40, 0, 0, 0, 0, hknpVehicleDefaultSteeringClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12300

// @f4 0x142b12360
// `dynamic initializer for 'hknpVehicleDefaultSteeringTypeInfo''   hknpvehicledefaultsteeringreflection.cpp:104
namespace f4m_142b12370 {
extern uint64_t DAT_146575a28;
extern const char* hknpVehicleDefaultSteeringTypeInfo_f;
extern void* DAT_146575a20;
extern const char* DAT_146575a08;
extern void (*DAT_146575a10)();
extern void (*DAT_146575a18)();

void* getVtablehknpVehicleDefaultSteering_f();
void finishLoadedObjecthknpVehicleDefaultSteering_2();
void cleanupLoadedObjecthknpVehicleDefaultSteering_2();

// Fills a global class descriptor record.
void init_hknpVehicleDefaultSteeringTypeInfo()
{
    void* parent = getVtablehknpVehicleDefaultSteering_f();
    DAT_146575a28 = 0x28;
    hknpVehicleDefaultSteeringTypeInfo_f = "hknpVehicleDefaultSteering";
    DAT_146575a08 = "!hknpVehicleDefaultSteering";
    DAT_146575a10 = finishLoadedObjecthknpVehicleDefaultSteering_2;
    DAT_146575a18 = cleanupLoadedObjecthknpVehicleDefaultSteering_2;
    DAT_146575a20 = parent;
}
}   // namespace f4m_142b12370
