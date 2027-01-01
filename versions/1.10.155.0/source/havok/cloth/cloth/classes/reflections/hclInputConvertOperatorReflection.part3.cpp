#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfbe30
// cleanupLoadedObjecthclInputConvertOperator   hclinputconvertoperatorreflection.cpp:78
namespace f4m_141dfbe40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclInputConvertOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfbe40

// @f4 0x141dfbe90
// hclInputConvertOperator::hclInputConvertOperator   hclinputconvertoperator.h:77
namespace f4m_141dfbea0 {
// The default constructor of hclInputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbea0 {
    NameString_141dfbea0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfbea0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator();
    virtual ~hclInputConvertOperator();
};

hclInputConvertOperator::hclInputConvertOperator()
{
    type = 14;
}
}   // namespace f4m_141dfbea0

// @f4 0x142b0c820
// `dynamic initializer for 'hclInputConvertOperatorClass''   hclinputconvertoperatorreflection.cpp:62
namespace f4m_142b0c830 {
extern unsigned char hclInputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclInputConvertOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclInputConvertOperatorClass()
{
    hkClass_ctor(hclInputConvertOperatorClass_f, "hclInputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclInputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c830

// @f4 0x142b0c890
// `dynamic initializer for 'hclInputConvertOperatorTypeInfo''   hclinputconvertoperatorreflection.cpp:104
namespace f4m_142b0c8a0 {
extern const void* hclInputConvertOperatorTypeInfo_f;
extern const void* DAT_146571d68;
extern void (*DAT_146571d70)();
extern void (*DAT_146571d78)();
extern void* DAT_146571d80;
extern unsigned __int64 DAT_146571d88;
extern char DAT_142e88900[];
extern char DAT_142e88918[];
void* getVtablehclInputConvertOperator();
void finishLoadedObjecthclInputConvertOperator();
void cleanupLoadedObjecthclInputConvertOperator_f();

void init_hclInputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclInputConvertOperator();
	hclInputConvertOperatorTypeInfo_f = DAT_142e88900;
	DAT_146571d68 = DAT_142e88918;
	DAT_146571d70 = finishLoadedObjecthclInputConvertOperator;
	DAT_146571d78 = cleanupLoadedObjecthclInputConvertOperator_f;
	DAT_146571d80 = pResult;
	DAT_146571d88 = 0x58;
}
}   // namespace f4m_142b0c8a0
