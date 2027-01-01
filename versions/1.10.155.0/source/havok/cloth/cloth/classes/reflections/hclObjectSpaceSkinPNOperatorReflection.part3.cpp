#include "f4_common.h"


// @f4 0x141dfe970
// cleanupLoadedObjecthclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperatorreflection.cpp:78
namespace f4m_141dfe980 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfe980

// @f4 0x141dfe9b0
// hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator   hclobjectspaceskinoperator.h:95
namespace f4m_141dfe9c0 {
// The default constructor of hclObjectSpaceSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe9c0 {
    NameString_141dfe9c0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfe9c0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinOperator : public hclOperator {
public:
    hclObjectSpaceSkinOperator();
    virtual ~hclObjectSpaceSkinOperator();
};

hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator()
{
    type = 0;
}
}   // namespace f4m_141dfe9c0

// @f4 0x141dfe9f0
// hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperator.h:72
namespace f4m_141dfea00 {
// The default constructor of hclObjectSpaceSkinPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (23).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfea00 {
    NameString_141dfea00() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfea00   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator();
    virtual ~hclObjectSpaceSkinPNOperator();
};

hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator()
{
    type = 23;
}
}   // namespace f4m_141dfea00

// @f4 0x142b0d1a0
// `dynamic initializer for 'hclObjectSpaceSkinPNOperatorTypeInfo''   hclobjectspaceskinpnoperatorreflection.cpp:104
namespace f4m_142b0d1b0 {
extern const void* hclObjectSpaceSkinPNOperatorTypeInfo_f;
extern const void* DAT_146572328;
extern void (*DAT_146572330)();
extern void (*DAT_146572338)();
extern void* DAT_146572340;
extern unsigned __int64 DAT_146572348;
extern char DAT_142e89840[];
extern char DAT_142e89860[];
void* getVtablehclObjectSpaceSkinPNOperator();
void finishLoadedObjecthclObjectSpaceSkinPNOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNOperator_f();

void init_hclObjectSpaceSkinPNOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNOperator();
	hclObjectSpaceSkinPNOperatorTypeInfo_f = DAT_142e89840;
	DAT_146572328 = DAT_142e89860;
	DAT_146572330 = finishLoadedObjecthclObjectSpaceSkinPNOperator;
	DAT_146572338 = cleanupLoadedObjecthclObjectSpaceSkinPNOperator_f;
	DAT_146572340 = pResult;
	DAT_146572348 = 0xc0;
}
}   // namespace f4m_142b0d1b0
