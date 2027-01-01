#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03b10
// finishLoadedObjecthclTransformSetDefinition   hcltransformsetdefinitionreflection.cpp:87
namespace f4m_141e03b20 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e8ec08[];

void finishLoadedObjecthclTransformSetDefinition_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e8ec08);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141e03b20

// @f4 0x141e03b40
// cleanupLoadedObjecthclTransformSetDefinition   hcltransformsetdefinitionreflection.cpp:93
namespace f4m_141e03b50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclTransformSetDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03b50

// @f4 0x141e03b50
// getVtablehclTransformSetDefinition   hcltransformsetdefinitionreflection.cpp:97
namespace f4m_141e03b60 {
void hkStringPtr_ctor(void*, int);

class hclTransformSetDefinition {
public:
    virtual void Update();
    uint8_t pad8[0x8];
    uint8_t member[16];
};

void* getVtablehclTransformSetDefinition_f()
{
    hclTransformSetDefinition obj;
    hkStringPtr_ctor(obj.member, 0);
    return *(void**)&obj;
}
}   // namespace f4m_141e03b60

// @f4 0x142b0f820
// `dynamic initializer for 'hclTransformSetDefinitionClass''   hcltransformsetdefinitionreflection.cpp:77
namespace f4m_142b0f830 {
extern unsigned char hclTransformSetDefinitionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclTransformSetDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclTransformSetDefinitionClass()
{
    hkClass_ctor(hclTransformSetDefinitionClass_f, "hclTransformSetDefinition", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hclTransformSetDefinitionClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f830

// @f4 0x142b0f890
// `dynamic initializer for 'hclTransformSetDefinitionTypeInfo''   hcltransformsetdefinitionreflection.cpp:119
namespace f4m_142b0f8a0 {
// Havok runtime type information for a reflected class (hkTypeInfo layout).
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;      // 0x08
    void (*m_finishLoadedObjectFunction)();   // 0x10
    void (*m_cleanupLoadedObjectFunction)();  // 0x18
    const void* m_vtable;          // 0x20
    size_t m_size;                 // 0x28
};

extern hkTypeInfo hclTransformSetDefinitionTypeInfo_f;

const void* getVtablehclTransformSetDefinition_f();
void finishLoadedObjecthclTransformSetDefinition_2();
void cleanupLoadedObjecthclTransformSetDefinition_2();

// Static initializer: fills in the type information of hclTransformSetDefinition.
void init_hclTransformSetDefinitionTypeInfo()
{
    const void* vtable = getVtablehclTransformSetDefinition_f();
    hclTransformSetDefinitionTypeInfo_f.m_typeName = "hclTransformSetDefinition";
    hclTransformSetDefinitionTypeInfo_f.m_scopedName = "!hclTransformSetDefinition";
    hclTransformSetDefinitionTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthclTransformSetDefinition_2;
    hclTransformSetDefinitionTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclTransformSetDefinition_2;
    hclTransformSetDefinitionTypeInfo_f.m_vtable = vtable;
    hclTransformSetDefinitionTypeInfo_f.m_size = 0x20;
}
}   // namespace f4m_142b0f8a0
