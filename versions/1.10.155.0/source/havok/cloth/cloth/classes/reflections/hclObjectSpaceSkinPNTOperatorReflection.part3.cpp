#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dfef80
// cleanupLoadedObjecthclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperatorreflection.cpp:78
namespace f4m_141dfef90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfef90

// @f4 0x141dfefc0
// hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperator.h:73
namespace f4m_141dfefd0 {
// The default constructor of hclObjectSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (24).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfefd0 {
    NameString_141dfefd0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfefd0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator();
    virtual ~hclObjectSpaceSkinPNTOperator();
};

hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator()
{
    type = 24;
}
}   // namespace f4m_141dfefd0

// @f4 0x142b0d4c0
// `dynamic initializer for 'hclObjectSpaceSkinPNTOperatorClass''   hclobjectspaceskinpntoperatorreflection.cpp:62
namespace f4m_142b0d4d0 {
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTOperatorClass_f, "hclObjectSpaceSkinPNTOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d4d0

// @f4 0x142b0d530
// `dynamic initializer for 'hclObjectSpaceSkinPNTOperatorTypeInfo''   hclobjectspaceskinpntoperatorreflection.cpp:104
namespace f4m_142b0d540 {
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo_f;
extern const void* DAT_146572598;
extern void (*DAT_1465725a0)();
extern void (*DAT_1465725a8)();
extern void* DAT_1465725b0;
extern unsigned __int64 DAT_1465725b8;
extern char DAT_142e8a220[];
extern char DAT_142e8a240[];
void* getVtablehclObjectSpaceSkinPNTOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f();

void init_hclObjectSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTOperator();
	hclObjectSpaceSkinPNTOperatorTypeInfo_f = DAT_142e8a220;
	DAT_146572598 = DAT_142e8a240;
	DAT_1465725a0 = finishLoadedObjecthclObjectSpaceSkinPNTOperator;
	DAT_1465725a8 = cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f;
	DAT_1465725b0 = pResult;
	DAT_1465725b8 = 0xc0;
}
}   // namespace f4m_142b0d540
