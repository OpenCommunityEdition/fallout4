#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc720
// cleanupLoadedObjecthclMeshMeshDeformOperator   hclmeshmeshdeformoperatorreflection.cpp:189
namespace f4m_141dfc730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshMeshDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc730

// @f4 0x141dfc7a0
// hclMeshMeshDeformOperator::hclMeshMeshDeformOperator   hclmeshmeshdeformoperator.h:147
namespace f4m_141dfc7b0 {
// The default constructor of hclMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc7b0 {
    NameString_141dfc7b0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc7b0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator();
    virtual ~hclMeshMeshDeformOperator();
};

hclMeshMeshDeformOperator::hclMeshMeshDeformOperator()
{
    type = 5;
}
}   // namespace f4m_141dfc7b0

// @f4 0x142b0cc60
// `dynamic initializer for 'hclMeshMeshDeformOperatorTypeInfo''   hclmeshmeshdeformoperatorreflection.cpp:215
namespace f4m_142b0cc70 {
extern const void* hclMeshMeshDeformOperatorTypeInfo_f;
extern const void* DAT_146571fd8;
extern void (*DAT_146571fe0)();
extern void (*DAT_146571fe8)();
extern void* DAT_146571ff0;
extern unsigned __int64 DAT_146571ff8;
extern char DAT_142ddfa28[];
extern char DAT_142e89030[];
void* getVtablehclMeshMeshDeformOperator();
void finishLoadedObjecthclMeshMeshDeformOperator();
void cleanupLoadedObjecthclMeshMeshDeformOperator_f();

void init_hclMeshMeshDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclMeshMeshDeformOperator();
	hclMeshMeshDeformOperatorTypeInfo_f = DAT_142ddfa28;
	DAT_146571fd8 = DAT_142e89030;
	DAT_146571fe0 = finishLoadedObjecthclMeshMeshDeformOperator;
	DAT_146571fe8 = cleanupLoadedObjecthclMeshMeshDeformOperator_f;
	DAT_146571ff0 = pResult;
	DAT_146571ff8 = 0x68;
}
}   // namespace f4m_142b0cc70
