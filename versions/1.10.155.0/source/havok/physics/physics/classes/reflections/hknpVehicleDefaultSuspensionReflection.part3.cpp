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
