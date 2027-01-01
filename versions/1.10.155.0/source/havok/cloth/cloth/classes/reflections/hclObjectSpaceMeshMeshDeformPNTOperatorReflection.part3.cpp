#include "f4_common.h"
#include <stdint.h>

// @f4 0x141dfe070
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:78
namespace f4m_141dfe080 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfe080

// @f4 0x141dfe110
// hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperator.h:65
namespace f4m_141dfe120 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (32).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe120 {
    NameString_141dfe120() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfe120   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator()
{
    type = 32;
}
}   // namespace f4m_141dfe120

// @f4 0x142b0cf90
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTOperatorClass''   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:62
namespace f4m_142b0cfa0 {
extern const char hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTOperatorClass_f, "hclObjectSpaceMeshMeshDeformPNTOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0cfa0

// @f4 0x142b0d000
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo''   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:104
namespace f4m_142b0d010 {
extern const void* hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_f;
extern const void* DAT_146572228;
extern void (*DAT_146572230)();
extern void (*DAT_146572238)();
extern void* DAT_146572240;
extern unsigned __int64 DAT_146572248;
extern char DAT_142e895a0[];
extern char DAT_142e895c8[];
void* getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f();

void init_hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_f = DAT_142e895a0;
	DAT_146572228 = DAT_142e895c8;
	DAT_146572230 = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator;
	DAT_146572238 = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f;
	DAT_146572240 = pResult;
	DAT_146572248 = 0xc8;
}
}   // namespace f4m_142b0d010
