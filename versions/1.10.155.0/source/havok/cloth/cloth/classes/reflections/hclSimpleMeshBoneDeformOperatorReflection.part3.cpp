#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e00d20
// cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair   hclsimplemeshbonedeformoperatorreflection.cpp:69
namespace f4m_141e00d30 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair_f()
{
}
}   // namespace f4m_141e00d30

// @f4 0x141e00d70
// cleanupLoadedObjecthclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperatorreflection.cpp:126
namespace f4m_141e00d80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00d80

// @f4 0x141e00de0
// hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperator.h:101
namespace f4m_141e00df0 {
// The default constructor of hclSimpleMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00df0 {
    NameString_141e00df0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e00df0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator();
    virtual ~hclSimpleMeshBoneDeformOperator();
};

hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator()
{
    type = 17;
}
}   // namespace f4m_141e00df0

// @f4 0x142b0e330
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorClass''   hclsimplemeshbonedeformoperatorreflection.cpp:110
namespace f4m_142b0e340 {
extern unsigned char hclSimpleMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimpleMeshBoneDeformOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorClass_f, "hclSimpleMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e340

// @f4 0x142b0e3a0
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorTriangleBonePairClass''   hclsimplemeshbonedeformoperatorreflection.cpp:59
namespace f4m_142b0e3b0 {
extern unsigned char hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclSimpleMeshBoneDeformOperatorTriangleBonePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorTriangleBonePairClass_f, "hclSimpleMeshBoneDeformOperatorTriangleBonePair", 0, 4, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e3b0

// @f4 0x142b0e400
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorTypeInfo''   hclsimplemeshbonedeformoperatorreflection.cpp:152
namespace f4m_142b0e410 {
extern const void* hclSimpleMeshBoneDeformOperatorTypeInfo_f;
extern const void* DAT_146572f98;
extern void (*DAT_146572fa0)();
extern void (*DAT_146572fa8)();
extern void* DAT_146572fb0;
extern unsigned __int64 DAT_146572fb8;
extern char DAT_142e8c0c8[];
extern char DAT_142e8c0e8[];
void* getVtablehclSimpleMeshBoneDeformOperator();
void finishLoadedObjecthclSimpleMeshBoneDeformOperator();
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f();

void init_hclSimpleMeshBoneDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclSimpleMeshBoneDeformOperator();
	hclSimpleMeshBoneDeformOperatorTypeInfo_f = DAT_142e8c0c8;
	DAT_146572f98 = DAT_142e8c0e8;
	DAT_146572fa0 = finishLoadedObjecthclSimpleMeshBoneDeformOperator;
	DAT_146572fa8 = cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f;
	DAT_146572fb0 = pResult;
	DAT_146572fb8 = 0x48;
}
}   // namespace f4m_142b0e410
