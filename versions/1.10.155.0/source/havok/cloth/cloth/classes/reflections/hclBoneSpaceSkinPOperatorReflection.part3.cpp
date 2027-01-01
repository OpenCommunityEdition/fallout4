#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7e30
// cleanupLoadedObjecthclBoneSpaceSkinPOperator   hclbonespaceskinpoperatorreflection.cpp:78
namespace f4m_141df7e40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7e40

// @f4 0x141df7e70
// hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator   hclbonespaceskinpoperator.h:71
namespace f4m_141df7e80 {
// The default constructor of hclBoneSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (18).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7e80 {
    NameString_141df7e80() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7e80   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPOperator : public hclOperator {
public:
    hclBoneSpaceSkinPOperator();
    virtual ~hclBoneSpaceSkinPOperator();
};

hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator()
{
    type = 18;
}
}   // namespace f4m_141df7e80

// @f4 0x142b0b980
// `dynamic initializer for 'hclBoneSpaceSkinPOperatorClass''   hclbonespaceskinpoperatorreflection.cpp:62
namespace f4m_142b0b990 {
extern unsigned char hclBoneSpaceSkinPOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPOperatorClass_f, "hclBoneSpaceSkinPOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b990

// @f4 0x142b0b9f0
// `dynamic initializer for 'hclBoneSpaceSkinPOperatorTypeInfo''   hclbonespaceskinpoperatorreflection.cpp:104
namespace f4m_142b0ba00 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclBoneSpaceSkinPOperatorTypeInfo_f;
void finishLoadedObjecthclBoneSpaceSkinPOperator(void* object, int finishing);
void cleanupLoadedObjecthclBoneSpaceSkinPOperator_2(void* object);
const void* getVtablehclBoneSpaceSkinPOperator();

void init_hclBoneSpaceSkinPOperatorTypeInfo()
{
    hclBoneSpaceSkinPOperatorTypeInfo_f.Initialize("hclBoneSpaceSkinPOperator", "!hclBoneSpaceSkinPOperator",
                             finishLoadedObjecthclBoneSpaceSkinPOperator, cleanupLoadedObjecthclBoneSpaceSkinPOperator_2, getVtablehclBoneSpaceSkinPOperator(), 0xb0);
}
}   // namespace f4m_142b0ba00
