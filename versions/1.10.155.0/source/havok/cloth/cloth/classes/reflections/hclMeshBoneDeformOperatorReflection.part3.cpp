#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc300
// cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair   hclmeshbonedeformoperatorreflection.cpp:69
namespace f4m_141dfc310 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair_f()
{
}
}   // namespace f4m_141dfc310

// @f4 0x141dfc350
// cleanupLoadedObjecthclMeshBoneDeformOperator   hclmeshbonedeformoperatorreflection.cpp:126
namespace f4m_141dfc360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshBoneDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc360

// @f4 0x141dfc3c0
// hclMeshBoneDeformOperator::hclMeshBoneDeformOperator   hclmeshbonedeformoperator.h:109
namespace f4m_141dfc3d0 {
// The default constructor of hclMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc3d0 {
    NameString_141dfc3d0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc3d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator();
    virtual ~hclMeshBoneDeformOperator();
};

hclMeshBoneDeformOperator::hclMeshBoneDeformOperator()
{
    type = 16;
}
}   // namespace f4m_141dfc3d0

// @f4 0x142b0ca30
// `dynamic initializer for 'hclMeshBoneDeformOperatorClass''   hclmeshbonedeformoperatorreflection.cpp:110
namespace f4m_142b0ca40 {
extern unsigned char hclMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclMeshBoneDeformOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorClass_f, "hclMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ca40

// @f4 0x142b0caa0
// `dynamic initializer for 'hclMeshBoneDeformOperatorTriangleBonePairClass''   hclmeshbonedeformoperatorreflection.cpp:59
namespace f4m_142b0cab0 {
extern unsigned char hclMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclMeshBoneDeformOperatorTriangleBonePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorTriangleBonePairClass_f, "hclMeshBoneDeformOperatorTriangleBonePair", 0, 80, 0, 0, 0, 0, hclMeshBoneDeformOperator_TriangleBonePairClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cab0

// @f4 0x142b0cb00
// `dynamic initializer for 'hclMeshBoneDeformOperatorTypeInfo''   hclmeshbonedeformoperatorreflection.cpp:152
namespace f4m_142b0cb10 {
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

extern ClothTypeInfo hclMeshBoneDeformOperatorTypeInfo_f;
void finishLoadedObjecthclMeshBoneDeformOperator(void* object, int finishing);
void cleanupLoadedObjecthclMeshBoneDeformOperator_2(void* object);
const void* getVtablehclMeshBoneDeformOperator();

void init_hclMeshBoneDeformOperatorTypeInfo()
{
    hclMeshBoneDeformOperatorTypeInfo_f.Initialize("hclMeshBoneDeformOperator", "!hclMeshBoneDeformOperator",
                             finishLoadedObjecthclMeshBoneDeformOperator, cleanupLoadedObjecthclMeshBoneDeformOperator_2, getVtablehclMeshBoneDeformOperator(), 0x48);
}
}   // namespace f4m_142b0cb10
