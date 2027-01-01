#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a98950
// cleanupLoadedObjecthkxVertexAnimationUsageMap   hkxvertexanimationreflection.cpp:72
namespace f4m_141a98960 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkxVertexAnimationUsageMap_f() {
}
}   // namespace f4m_141a98960

// @f4 0x141a98990
// cleanupLoadedObjecthkxVertexAnimation   hkxvertexanimationreflection.cpp:129
namespace f4m_141a989a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxVertexAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a989a0

// @f4 0x141a989a0
// getVtablehkxVertexAnimation   hkxvertexanimationreflection.cpp:133
namespace f4m_141a989b0 {
extern "C" void hkxVertexBuffer_ctor(void* self, int flag);
extern "C" char DAT_142e04a28;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x18];
    char m_rest[0xa0];
};

// src: PC_PDB_2019 0x141a989b0
void* getVtablehkxVertexAnimation_f()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e04a28;
    hkxVertexBuffer_ctor((char*)&obj + 0x18, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141a989b0

// @f4 0x141a98a40
// hkxVertexAnimation::hkxVertexAnimation   hkxvertexanimation.inl:16
namespace f4m_141a98a50 {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag_141a98a50 { public: int m_finishing; };

extern const void* const DAT_142e04a28[];

extern "C" void hkxVertexBuffer_ctor(void* self, hkFinishLoadedObjectFlag_141a98a50 flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* hkxVertexAnimation_ctor(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag_141a98a50 flag)
{
    self->m_vtable = DAT_142e04a28;
    hkxVertexBuffer_ctor(&self->m_vertData, flag);
    return self;
}
}   // namespace f4m_141a98a50

// @f4 0x141a98e10
// hkxVertexAnimation::`scalar deleting destructor'
namespace f4m_141a98e20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexAnimation_dtor(void* self);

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

hkObj* target_141a98e20(hkObj* self, uint32_t flags) {
    hkxVertexAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a98e20

// @f4 0x142ae9ef0
// `dynamic initializer for 'hkxVertexAnimationClass''   hkxvertexanimationreflection.cpp:113
namespace f4m_142ae9f00 {
extern unsigned char hkxVertexAnimationClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxVertexAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxVertexAnimationClass()
{
    hkClass_ctor(hkxVertexAnimationClass_f, "hkxVertexAnimation", hkReferencedObjectClass_f, 192, 0, 0, 0, 0, hkxVertexAnimationClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9f00

// @f4 0x142ae9f60
// `dynamic initializer for 'hkxVertexAnimationTypeInfo''   hkxvertexanimationreflection.cpp:155
namespace f4m_142ae9f70 {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry hkxVertexAnimationTypeInfo_f;
// Returns the hkClass of hkxVertexAnimation.
void* getVtablehkxVertexAnimation_f();
void finishLoadedObjecthkxVertexAnimation(void* object);
void cleanupLoadedObjecthkxVertexAnimation_f(void* object);

// src: string "hkxVertexAnimation" - static initializer of its class entry.
void init_hkxVertexAnimationTypeInfo()
{
    void* classInfo = getVtablehkxVertexAnimation_f();
    hkxVertexAnimationTypeInfo_f.name = "hkxVertexAnimation";
    hkxVertexAnimationTypeInfo_f.scopedName = "!hkxVertexAnimation";
    hkxVertexAnimationTypeInfo_f.finishFunction = finishLoadedObjecthkxVertexAnimation;
    hkxVertexAnimationTypeInfo_f.cleanupFunction = cleanupLoadedObjecthkxVertexAnimation_f;
    hkxVertexAnimationTypeInfo_f.classInfo = classInfo;
    hkxVertexAnimationTypeInfo_f.size = 0xc0;
}
}   // namespace f4m_142ae9f70

// @f4 0x142ae9fc0
// `dynamic initializer for 'hkxVertexAnimationUsageMapClass''   hkxvertexanimationreflection.cpp:62
namespace f4m_142ae9fd0 {
extern unsigned char hkxVertexAnimation_UsageMapClass_Members_f[];
extern unsigned char hkxVertexAnimationUsageMapClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxVertexAnimationUsageMapClass()
{
    hkClass_ctor(hkxVertexAnimationUsageMapClass_f, "hkxVertexAnimationUsageMap", 0, 4, 0, 0, 0, 0, hkxVertexAnimation_UsageMapClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9fd0

// @f4 0x142aea020
// `dynamic initializer for 'hkxVertexAnimation_UsageMapClass_Members''   hkxvertexanimationreflection.cpp:44
namespace f4m_142aea030 {
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t DAT_143840560;

void init_hkxVertexAnimation_UsageMapClass_Members()
{
    DAT_143840560 = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace f4m_142aea030
