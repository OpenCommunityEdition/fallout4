#include "f4_common.h"


// @f4 0x141dfedf0
// cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperatorreflection.cpp:78
namespace f4m_141dfee00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfee00

// @f4 0x141dfee30
// hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperator.h:73
namespace f4m_141dfee40 {
// The default constructor of hclObjectSpaceSkinPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (25).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfee40 {
    NameString_141dfee40() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfee40   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator();
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator()
{
    type = 25;
}
}   // namespace f4m_141dfee40

// @f4 0x142b0d3f0
// `dynamic initializer for 'hclObjectSpaceSkinPNTBOperatorClass''   hclobjectspaceskinpntboperatorreflection.cpp:62
namespace f4m_142b0d400 {
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTBOperatorClass_f, "hclObjectSpaceSkinPNTBOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d400

// @f4 0x142b0d460
// `dynamic initializer for 'hclObjectSpaceSkinPNTBOperatorTypeInfo''   hclobjectspaceskinpntboperatorreflection.cpp:104
namespace f4m_142b0d470 {
extern const void* hclObjectSpaceSkinPNTBOperatorTypeInfo_f;
extern const void* DAT_146572518;
extern void (*DAT_146572520)();
extern void (*DAT_146572528)();
extern void* DAT_146572530;
extern unsigned __int64 DAT_146572538;
extern char DAT_142e8a120[];
extern char DAT_142e8a140[];
void* getVtablehclObjectSpaceSkinPNTBOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTBOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f();

void init_hclObjectSpaceSkinPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTBOperator();
	hclObjectSpaceSkinPNTBOperatorTypeInfo_f = DAT_142e8a120;
	DAT_146572518 = DAT_142e8a140;
	DAT_146572520 = finishLoadedObjecthclObjectSpaceSkinPNTBOperator;
	DAT_146572528 = cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f;
	DAT_146572530 = pResult;
	DAT_146572538 = 0xc0;
}
}   // namespace f4m_142b0d470
