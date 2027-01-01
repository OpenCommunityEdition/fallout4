#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffd60
// finishLoadedObjecthclShadowBufferDefinition   hclshadowbufferdefinitionreflection.cpp:71
namespace f4m_141dffd70 {
extern const void* DAT_142e868c8[];
extern const void* DAT_142e8a998[];

struct ShadowBufferDefinitionStorage
{
    const void* vtable;
    unsigned __int64 referenceState;
    void* name;
};

extern void hkStringPtr_ctor(void* name);

// src: RTTI hclBufferDefinition and hclShadowBufferDefinition vtables; reasoned initialization name.
void InitializeShadowBufferDefinition(ShadowBufferDefinitionStorage* definition)
{
    if (definition) {
        definition->vtable = DAT_142e868c8;
        hkStringPtr_ctor(&definition->name);
        definition->vtable = DAT_142e8a998;
    }
}
}   // namespace f4m_141dffd70

// @f4 0x141dffda0
// cleanupLoadedObjecthclShadowBufferDefinition   hclshadowbufferdefinitionreflection.cpp:77
namespace f4m_141dffdb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclShadowBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dffdb0

// @f4 0x141dffdb0
// getVtablehclShadowBufferDefinition   hclshadowbufferdefinitionreflection.cpp:81
namespace f4m_141dffdc0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e868c8[];
extern const void* const DAT_142e8a998[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dffdc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclShadowBufferDefinition_f()
{
    ConstraintSet141dffdc0 object;
    object.vftable = DAT_142e868c8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8a998;
}
}   // namespace f4m_141dffdc0

// @f4 0x142b0da90
// `dynamic initializer for 'hclShadowBufferDefinitionClass''   hclshadowbufferdefinitionreflection.cpp:61
namespace f4m_142b0daa0 {
extern unsigned char hclShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclShadowBufferDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclShadowBufferDefinitionClass()
{
    hkClass_ctor(hclShadowBufferDefinitionClass_f, "hclShadowBufferDefinition", hclBufferDefinitionClass, 96, 0, 0, 0, 0, hclShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0daa0

// @f4 0x142b0db00
// `dynamic initializer for 'hclShadowBufferDefinitionTypeInfo''   hclshadowbufferdefinitionreflection.cpp:103
namespace f4m_142b0db10 {
typedef void (*Callback)();

extern const char* hclShadowBufferDefinitionTypeInfo_f;
extern const char* DAT_146572958;
extern Callback DAT_146572960;
extern char* DAT_146572968;
extern void* DAT_146572970;
extern uint64_t DAT_146572978;

extern char cleanupLoadedObjecthclShadowBufferDefinition_2;
void* getVtablehclShadowBufferDefinition_f();
void finishLoadedObjecthclShadowBufferDefinition_f();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hclShadowBufferDefinitionTypeInfo() {
    void* parent = getVtablehclShadowBufferDefinition_f();
    hclShadowBufferDefinitionTypeInfo_f = "hclShadowBufferDefinition";
    DAT_146572958 = "!hclShadowBufferDefinition";
    DAT_146572960 = finishLoadedObjecthclShadowBufferDefinition_f;
    DAT_146572968 = &cleanupLoadedObjecthclShadowBufferDefinition_2;
    DAT_146572970 = parent;
    DAT_146572978 = 0x60;
}
}   // namespace f4m_142b0db10
