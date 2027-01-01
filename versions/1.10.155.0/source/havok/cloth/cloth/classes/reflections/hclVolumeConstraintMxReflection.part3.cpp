#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e050c0
// cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData   hclvolumeconstraintmxreflection.cpp:72
namespace f4m_141e050d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData_f()
{
}
}   // namespace f4m_141e050d0

// @f4 0x141e050d0
// cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData   hclvolumeconstraintmxreflection.cpp:119
namespace f4m_141e050e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData_f()
{
}
}   // namespace f4m_141e050e0

// @f4 0x141e050e0
// cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData   hclvolumeconstraintmxreflection.cpp:166
namespace f4m_141e050f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData_f()
{
}
}   // namespace f4m_141e050f0

// @f4 0x141e050f0
// cleanupLoadedObjecthclVolumeConstraintMxApplySingleData   hclvolumeconstraintmxreflection.cpp:213
namespace f4m_141e05100 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplySingleData_f()
{
}
}   // namespace f4m_141e05100

// @f4 0x141e05140
// cleanupLoadedObjecthclVolumeConstraintMx   hclvolumeconstraintmxreflection.cpp:270
namespace f4m_141e05150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraintMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05150

// @f4 0x141e05240
// hclVolumeConstraintMx::hclVolumeConstraintMx   hclvolumeconstraintmx.h:148
namespace f4m_141e05250 {
// The default constructor of hclVolumeConstraintMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e05250 {
    NameString_141e05250() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e05250   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx();
    virtual ~hclVolumeConstraintMx();
};

hclVolumeConstraintMx::hclVolumeConstraintMx()
{
    type = 17;
}
}   // namespace f4m_141e05250

// @f4 0x141e055d0
// hclVolumeConstraintMx::`scalar deleting destructor'
namespace f4m_141e055e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct hclVolumeConstraintMx
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    hclVolumeConstraintMx* hclVolumeConstraintMx_scalar_deleting_destructor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclVolumeConstraintMx_dtor(hclVolumeConstraintMx* constraint);

hclVolumeConstraintMx* hclVolumeConstraintMx::hclVolumeConstraintMx_scalar_deleting_destructor(uint32_t flags)
{
    hclVolumeConstraintMx_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x60;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace f4m_141e055e0

// @f4 0x142b10100
// `dynamic initializer for 'hclVolumeConstraintMxApplyBatchDataClass''   hclvolumeconstraintmxreflection.cpp:156
namespace f4m_142b10110 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hclVolumeConstraintMxApplyBatchDataClass_f;
extern const HkClassMember hclVolumeConstraintMx_ApplyBatchDataClass_Members[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hclVolumeConstraintMxApplyBatchDataClass()
{
    hkClass_ctor(&hclVolumeConstraintMxApplyBatchDataClass_f, "hclVolumeConstraintMxApplyBatchData", 0, 0x160,
                  0, 0, 0, 0, hclVolumeConstraintMx_ApplyBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10110

// @f4 0x142b10160
// `dynamic initializer for 'hclVolumeConstraintMxApplySingleDataClass''   hclvolumeconstraintmxreflection.cpp:203
namespace f4m_142b10170 {
extern unsigned char hclVolumeConstraintMx_ApplySingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxApplySingleDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxApplySingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxApplySingleDataClass_f, "hclVolumeConstraintMxApplySingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_ApplySingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10170

// @f4 0x142b101c0
// `dynamic initializer for 'hclVolumeConstraintMxClass''   hclvolumeconstraintmxreflection.cpp:254
namespace f4m_142b101d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclVolumeConstraintMxClass_f;
extern const hkClass hclConstraintSetClass;
extern const hkClassMember hclVolumeConstraintMxClass_Members;

hkClass* hkClass_ctor(hkClass* destination, const char* name, const hkClass* parent, int objectSize,
                     const hkClass* const* interfaces, int interfaceCount, const hkClassEnum* enums,
                     int enumCount, const hkClassMember* members, int memberCount, const void* defaults,
                     const hkCustomAttributes* attributes, unsigned int flags, int version);

// src: string "hclVolumeConstraintMx" in the reflection descriptor.
void InitializeHclVolumeConstraintMxClass()
{
    hkClass_ctor(&hclVolumeConstraintMxClass_f, "hclVolumeConstraintMx", &hclConstraintSetClass, 0x60,
                 nullptr, 0, nullptr, 0, &hclVolumeConstraintMxClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b101d0

// @f4 0x142b10230
// `dynamic initializer for 'hclVolumeConstraintMxFrameBatchDataClass''   hclvolumeconstraintmxreflection.cpp:62
namespace f4m_142b10240 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclVolumeConstraintMx_FrameBatchDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameBatchDataClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclVolumeConstraintMxFrameBatchDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameBatchDataClass_f, "hclVolumeConstraintMxFrameBatchData", 0, 352,
                  0, 0, 0, 0, hclVolumeConstraintMx_FrameBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10240

// @f4 0x142b10290
// `dynamic initializer for 'hclVolumeConstraintMxFrameSingleDataClass''   hclvolumeconstraintmxreflection.cpp:109
namespace f4m_142b102a0 {
extern unsigned char hclVolumeConstraintMx_FrameSingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameSingleDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxFrameSingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameSingleDataClass_f, "hclVolumeConstraintMxFrameSingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_FrameSingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b102a0

// @f4 0x142b102f0
// `dynamic initializer for 'hclVolumeConstraintMxTypeInfo''   hclvolumeconstraintmxreflection.cpp:296
namespace f4m_142b10300 {
extern const char* hclVolumeConstraintMxTypeInfo_f;
extern const char* DAT_146574488;
extern void* DAT_146574490;
extern void* DAT_146574498;
extern void* DAT_1465744a0;
extern unsigned __int64 DAT_1465744a8;
void* getVtablehclVolumeConstraintMx();
void finishLoadedObjecthclVolumeConstraintMx(void* apObject);
void cleanupLoadedObjecthclVolumeConstraintMx_f(void* apObject);

void init_hclVolumeConstraintMxTypeInfo()
{
	void* pType = getVtablehclVolumeConstraintMx();
	hclVolumeConstraintMxTypeInfo_f = "hclVolumeConstraintMx";
	DAT_146574488 = "!hclVolumeConstraintMx";
	DAT_146574490 = finishLoadedObjecthclVolumeConstraintMx;
	DAT_146574498 = cleanupLoadedObjecthclVolumeConstraintMx_f;
	DAT_1465744a0 = pType;
	DAT_1465744a8 = 0x60;
}
}   // namespace f4m_142b10300
