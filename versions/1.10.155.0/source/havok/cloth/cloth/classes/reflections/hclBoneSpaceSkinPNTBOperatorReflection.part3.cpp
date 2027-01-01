#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7b10
// cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator   hclbonespaceskinpntboperatorreflection.cpp:78
namespace f4m_141df7b20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7b20

// @f4 0x141df7b50
// hclBoneSpaceSkinPNTBOperator::hclBoneSpaceSkinPNTBOperator   hclbonespaceskinpntboperator.h:72
namespace f4m_141df7b60 {
// The default constructor of hclBoneSpaceSkinPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7b60 {
    NameString_141df7b60() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7b60   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator();
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

hclBoneSpaceSkinPNTBOperator::hclBoneSpaceSkinPNTBOperator()
{
    type = 21;
}
}   // namespace f4m_141df7b60

// @f4 0x142b0b7e0
// `dynamic initializer for 'hclBoneSpaceSkinPNTBOperatorClass''   hclbonespaceskinpntboperatorreflection.cpp:62
namespace f4m_142b0b7f0 {
extern unsigned char hclBoneSpaceSkinPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPNTBOperatorClass_f, "hclBoneSpaceSkinPNTBOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b7f0

// @f4 0x142b0b850
// `dynamic initializer for 'hclBoneSpaceSkinPNTBOperatorTypeInfo''   hclbonespaceskinpntboperatorreflection.cpp:104
namespace f4m_142b0b860 {
extern const void* hclBoneSpaceSkinPNTBOperatorTypeInfo_f;
extern const void* DAT_146571308;
extern void (*DAT_146571310)();
extern void (*DAT_146571318)();
extern void* DAT_146571320;
extern unsigned __int64 DAT_146571328;
extern char DAT_142e86340[];
extern char DAT_142e86360[];
void* getVtablehclBoneSpaceSkinPNTBOperator();
void finishLoadedObjecthclBoneSpaceSkinPNTBOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator_f();

void init_hclBoneSpaceSkinPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNTBOperator();
	hclBoneSpaceSkinPNTBOperatorTypeInfo_f = DAT_142e86340;
	DAT_146571308 = DAT_142e86360;
	DAT_146571310 = finishLoadedObjecthclBoneSpaceSkinPNTBOperator;
	DAT_146571318 = cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator_f;
	DAT_146571320 = pResult;
	DAT_146571328 = 0xb0;
}
}   // namespace f4m_142b0b860
