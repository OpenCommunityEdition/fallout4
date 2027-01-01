#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x1418b8d10
// finishLoadedObjecthkaAnimationContainer   hkaanimationcontainerreflection.cpp:77
namespace f4m_1418b8d20 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dceb78;

void finishLoadedObjecthkaAnimationContainer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dceb78;
    }
}
}   // namespace f4m_1418b8d20

// @f4 0x1418b8d30
// cleanupLoadedObjecthkaAnimationContainer   hkaanimationcontainerreflection.cpp:83
namespace f4m_1418b8d40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418b8d40

// @f4 0x1418b8d40
// getVtablehkaAnimationContainer   hkaanimationcontainerreflection.cpp:87
namespace f4m_1418b8d50 {
extern unsigned char DAT_142dceb78[];

void* getVtablehkaAnimationContainer_f()
{
    return DAT_142dceb78;
}
}   // namespace f4m_1418b8d50

// @f4 0x1418b9c40
// hkaAnimationContainer::`scalar deleting destructor'
namespace f4m_1418b9c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnimationContainer_dtor(void* self);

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

hkObj* target_1418b9c50(hkObj* self, uint32_t flags) {
    hkaAnimationContainer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418b9c50

// @f4 0x142ae2330
// `dynamic initializer for 'hkaAnimationContainerClass''   hkaanimationcontainerreflection.cpp:67
namespace f4m_142ae2340 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaAnimationContainerClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassMember const hkaAnimationContainerClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnimationContainer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnimationContainer()
{
    hkClass_ctor(&hkaAnimationContainerClass_f, "hkaAnimationContainer", &hkReferencedObjectClass_f, 0x60, 0, 0,
                  0, 0, hkaAnimationContainerClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142ae2340

// @f4 0x142ae23a0
// `dynamic initializer for 'hkaAnimationContainerTypeInfo''   hkaanimationcontainerreflection.cpp:109
namespace f4m_142ae23b0 {
extern const char* hkaAnimationContainerTypeInfo_f;
extern const char* DAT_145b073c8;
extern void* DAT_145b073d0;
extern void* DAT_145b073d8;
extern void* DAT_145b073e0;
extern unsigned __int64 DAT_145b073e8;
void* getVtablehkaAnimationContainer_f();
void finishLoadedObjecthkaAnimationContainer_f(void* apObject);
void cleanupLoadedObjecthkaAnimationContainer_f(void* apObject);

void init_hkaAnimationContainerTypeInfo()
{
	void* pType = getVtablehkaAnimationContainer_f();
	hkaAnimationContainerTypeInfo_f = "hkaAnimationContainer";
	DAT_145b073c8 = "!hkaAnimationContainer";
	DAT_145b073d0 = finishLoadedObjecthkaAnimationContainer_f;
	DAT_145b073d8 = cleanupLoadedObjecthkaAnimationContainer_f;
	DAT_145b073e0 = pType;
	DAT_145b073e8 = 0x60;
}
}   // namespace f4m_142ae23b0
