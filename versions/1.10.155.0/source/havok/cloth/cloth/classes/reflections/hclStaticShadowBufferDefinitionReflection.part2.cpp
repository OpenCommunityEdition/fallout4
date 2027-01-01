#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02b20
// finishLoadedObjecthclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:74
namespace f4m_141e02b30 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8da18;
extern "C" void hkStringPtr_ctor(void* self);

struct hclStaticShadowBufferDefinition_141e02b30 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void finishLoadedObjecthclStaticShadowBufferDefinition_f(hclStaticShadowBufferDefinition_141e02b30* self)
{
    if (self == nullptr) {
        return;
    }
    self->vtable = &DAT_142e868c8;
    hkStringPtr_ctor(&self->vtable10);
    self->vtable = &DAT_142e8da18;
}
}   // namespace f4m_141e02b30

// @f4 0x141e02b60
// cleanupLoadedObjecthclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:80
namespace f4m_141e02b70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStaticShadowBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02b70

// @f4 0x141e02b70
// getVtablehclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:84
namespace f4m_141e02b80 {
// Constructs the buffer member in place and returns its address.  src: reasoned name
extern "C" void hkStringPtr_ctor(void* member, int value);

// The buffer definition's vtable.  src: RTTI (??_7hclBufferDefinition@@6B@)
extern "C" char DAT_142e868c8[];

// The static shadow buffer definition's vtable.
// src: RTTI (??_7hclStaticShadowBufferDefinition@@6B@)
extern "C" char DAT_142e8da18[];

// The generic buffer definition.  src: RTTI (class key hclBufferDefinition)
struct hclBufferDefinition {
    void* vtbl;         // +0x00
    char pad08[8];      // +0x08
    char member[0x88];  // +0x10

    hclBufferDefinition()
    {
        vtbl = DAT_142e868c8;
        hkStringPtr_ctor(member, 0);
    }
};

// Returns the static shadow buffer definition's vtable for the class registry.
void* getVtablehclStaticShadowBufferDefinition_f()
{
    hclBufferDefinition instance;
    return DAT_142e8da18;
}
}   // namespace f4m_141e02b80

// @f4 0x142b0f060
// `dynamic initializer for 'hclStaticShadowBufferDefinitionClass''   hclstaticshadowbufferdefinitionreflection.cpp:64
namespace f4m_142b0f070 {
extern unsigned char hclStaticShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclStaticShadowBufferDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStaticShadowBufferDefinitionClass()
{
    hkClass_ctor(hclStaticShadowBufferDefinitionClass_f, "hclStaticShadowBufferDefinition", hclBufferDefinitionClass, 152, 0, 0, 0, 0, hclStaticShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f070

// @f4 0x142b0f0d0
// `dynamic initializer for 'hclStaticShadowBufferDefinitionTypeInfo''   hclstaticshadowbufferdefinitionreflection.cpp:106
namespace f4m_142b0f0e0 {
extern const void* hclStaticShadowBufferDefinitionTypeInfo_f;
extern const void* DAT_146573898;
extern void (*DAT_1465738a0)();
extern void (*DAT_1465738a8)();
extern void* DAT_1465738b0;
extern unsigned __int64 DAT_1465738b8;
extern char DAT_142e8da48[];
extern char DAT_142e8da68[];
void* getVtablehclStaticShadowBufferDefinition_f();
void finishLoadedObjecthclStaticShadowBufferDefinition_f();
void cleanupLoadedObjecthclStaticShadowBufferDefinition_f();

void init_hclStaticShadowBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclStaticShadowBufferDefinition_f();
	hclStaticShadowBufferDefinitionTypeInfo_f = DAT_142e8da48;
	DAT_146573898 = DAT_142e8da68;
	DAT_1465738a0 = finishLoadedObjecthclStaticShadowBufferDefinition_f;
	DAT_1465738a8 = cleanupLoadedObjecthclStaticShadowBufferDefinition_f;
	DAT_1465738b0 = pResult;
	DAT_1465738b8 = 0x98;
}
}   // namespace f4m_142b0f0e0
