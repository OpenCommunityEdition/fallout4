#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dff2a0
// cleanupLoadedObjecthclOutputConvertOperator   hcloutputconvertoperatorreflection.cpp:78
namespace f4m_141dff2b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclOutputConvertOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dff2b0

// @f4 0x141dff2e0
// hclOutputConvertOperator::hclOutputConvertOperator   hcloutputconvertoperator.h:78
namespace f4m_141dff2f0 {
// The default constructor of hclOutputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff2f0 {
    NameString_141dff2f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dff2f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator();
    virtual ~hclOutputConvertOperator();
};

hclOutputConvertOperator::hclOutputConvertOperator()
{
    type = 15;
}
}   // namespace f4m_141dff2f0

// @f4 0x142b0d660
// `dynamic initializer for 'hclOutputConvertOperatorClass''   hcloutputconvertoperatorreflection.cpp:62
namespace f4m_142b0d670 {
extern unsigned char hclOutputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclOutputConvertOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOutputConvertOperatorClass()
{
    hkClass_ctor(hclOutputConvertOperatorClass_f, "hclOutputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclOutputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0d670

// @f4 0x142b0d6d0
// `dynamic initializer for 'hclOutputConvertOperatorTypeInfo''   hcloutputconvertoperatorreflection.cpp:104
namespace f4m_142b0d6e0 {
extern const void* hclOutputConvertOperatorTypeInfo_f;
extern const void* DAT_146572698;
extern void (*DAT_1465726a0)();
extern void (*DAT_1465726a8)();
extern void* DAT_1465726b0;
extern unsigned __int64 DAT_1465726b8;
extern char DAT_142e8a450[];
extern char DAT_142e8a470[];
void* getVtablehclOutputConvertOperator();
void finishLoadedObjecthclOutputConvertOperator();
void cleanupLoadedObjecthclOutputConvertOperator_f();

void init_hclOutputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclOutputConvertOperator();
	hclOutputConvertOperatorTypeInfo_f = DAT_142e8a450;
	DAT_146572698 = DAT_142e8a470;
	DAT_1465726a0 = finishLoadedObjecthclOutputConvertOperator;
	DAT_1465726a8 = cleanupLoadedObjecthclOutputConvertOperator_f;
	DAT_1465726b0 = pResult;
	DAT_1465726b8 = 0x58;
}
}   // namespace f4m_142b0d6e0
