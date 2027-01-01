#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e012e0
// cleanupLoadedObjecthclSimulateOperator   hclsimulateoperatorreflection.cpp:77
namespace f4m_141e012f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimulateOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e012f0

// @f4 0x141e01320
// hclSimulateOperator::hclSimulateOperator   hclsimulateoperator.h:150
namespace f4m_141e01330 {
// The default constructor of hclSimulateOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01330 {
    NameString_141e01330() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e01330   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator();
    virtual ~hclSimulateOperator();
};

hclSimulateOperator::hclSimulateOperator()
{
    type = 1;
}
}   // namespace f4m_141e01330

// @f4 0x142b0e610
// `dynamic initializer for 'hclSimulateOperatorClass''   hclsimulateoperatorreflection.cpp:61
namespace f4m_142b0e620 {
extern unsigned char hclSimulateOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimulateOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimulateOperatorClass()
{
    hkClass_ctor(hclSimulateOperatorClass_f, "hclSimulateOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimulateOperatorClass_Members, 5, 0, 0, 0, 3);
}
}   // namespace f4m_142b0e620

// @f4 0x142b0e680
// `dynamic initializer for 'hclSimulateOperatorTypeInfo''   hclsimulateoperatorreflection.cpp:103
namespace f4m_142b0e690 {
extern const void* hclSimulateOperatorTypeInfo_f;
extern const void* DAT_146573138;
extern void (*DAT_146573140)();
extern void (*DAT_146573148)();
extern void* DAT_146573150;
extern unsigned __int64 DAT_146573158;
extern char DAT_142ddfde8[];
extern char DAT_142e8c590[];
void* getVtablehclSimulateOperator();
void finishLoadedObjecthclSimulateOperator();
void cleanupLoadedObjecthclSimulateOperator_f();

void init_hclSimulateOperatorTypeInfo()
{
	void* pResult = getVtablehclSimulateOperator();
	hclSimulateOperatorTypeInfo_f = DAT_142ddfde8;
	DAT_146573138 = DAT_142e8c590;
	DAT_146573140 = finishLoadedObjecthclSimulateOperator;
	DAT_146573148 = cleanupLoadedObjecthclSimulateOperator_f;
	DAT_146573150 = pResult;
	DAT_146573158 = 0x48;
}
}   // namespace f4m_142b0e690
