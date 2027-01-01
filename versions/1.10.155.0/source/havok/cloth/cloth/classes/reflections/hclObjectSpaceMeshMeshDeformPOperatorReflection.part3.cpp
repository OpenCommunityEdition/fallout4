#include "f4_common.h"


// @f4 0x141dfe4e0
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator   hclobjectspacemeshmeshdeformpoperatorreflection.cpp:78
namespace f4m_141dfe4f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfe4f0

// @f4 0x141dfe580
// hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator   hclobjectspacemeshmeshdeformpoperator.h:65
namespace f4m_141dfe590 {
// The default constructor of hclObjectSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (30).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe590 {
    NameString_141dfe590() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfe590   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator()
{
    type = 30;
}
}   // namespace f4m_141dfe590

// @f4 0x142b0d060
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPOperatorClass''   hclobjectspacemeshmeshdeformpoperatorreflection.cpp:62
namespace f4m_142b0d070 {
extern const char hclObjectSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPOperatorClass_f, "hclObjectSpaceMeshMeshDeformPOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d070

// @f4 0x142b0d0d0
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPOperatorTypeInfo''   hclobjectspacemeshmeshdeformpoperatorreflection.cpp:104
namespace f4m_142b0d0e0 {
extern const void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_f;
extern const void* DAT_1465722a8;
extern void (*DAT_1465722b0)();
extern void (*DAT_1465722b8)();
extern void* DAT_1465722c0;
extern unsigned __int64 DAT_1465722c8;
extern char DAT_142e896c0[];
extern char DAT_142e896e8[];
void* getVtablehclObjectSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator_f();

void init_hclObjectSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPOperator();
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_f = DAT_142e896c0;
	DAT_1465722a8 = DAT_142e896e8;
	DAT_1465722b0 = finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator;
	DAT_1465722b8 = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator_f;
	DAT_1465722c0 = pResult;
	DAT_1465722c8 = 0xc8;
}
}   // namespace f4m_142b0d0e0
