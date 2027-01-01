#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dff110
// cleanupLoadedObjecthclObjectSpaceSkinPOperator   hclobjectspaceskinpoperatorreflection.cpp:78
namespace f4m_141dff120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dff120

// @f4 0x141dff150
// hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator   hclobjectspaceskinpoperator.h:72
namespace f4m_141dff160 {
// The default constructor of hclObjectSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (22).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff160 {
    NameString_141dff160() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dff160   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator();
    virtual ~hclObjectSpaceSkinPOperator();
};

hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator()
{
    type = 22;
}
}   // namespace f4m_141dff160

// @f4 0x142b0d590
// `dynamic initializer for 'hclObjectSpaceSkinPOperatorClass''   hclobjectspaceskinpoperatorreflection.cpp:62
namespace f4m_142b0d5a0 {
extern unsigned char hclObjectSpaceSkinPOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPOperatorClass_f, "hclObjectSpaceSkinPOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d5a0

// @f4 0x142b0d600
// `dynamic initializer for 'hclObjectSpaceSkinPOperatorTypeInfo''   hclobjectspaceskinpoperatorreflection.cpp:104
namespace f4m_142b0d610 {
extern const void* hclObjectSpaceSkinPOperatorTypeInfo_f;
extern const void* DAT_146572618;
extern void (*DAT_146572620)();
extern void (*DAT_146572628)();
extern void* DAT_146572630;
extern unsigned __int64 DAT_146572638;
extern char DAT_142e8a320[];
extern char DAT_142e8a340[];
void* getVtablehclObjectSpaceSkinPOperator();
void finishLoadedObjecthclObjectSpaceSkinPOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPOperator_f();

void init_hclObjectSpaceSkinPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPOperator();
	hclObjectSpaceSkinPOperatorTypeInfo_f = DAT_142e8a320;
	DAT_146572618 = DAT_142e8a340;
	DAT_146572620 = finishLoadedObjecthclObjectSpaceSkinPOperator;
	DAT_146572628 = cleanupLoadedObjecthclObjectSpaceSkinPOperator_f;
	DAT_146572630 = pResult;
	DAT_146572638 = 0xc0;
}
}   // namespace f4m_142b0d610
