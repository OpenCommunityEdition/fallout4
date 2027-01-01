#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e01540
// cleanupLoadedObjecthclSkinOperator   hclskinoperatorreflection.cpp:153
namespace f4m_141e01550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSkinOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01550

// @f4 0x141e015b0
// hclSkinOperator::hclSkinOperator   hclskinoperator.h:173
namespace f4m_141e015c0 {
// The default constructor of hclSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e015c0 {
    NameString_141e015c0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e015c0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator();
    virtual ~hclSkinOperator();
};

hclSkinOperator::hclSkinOperator()
{
    type = 8;
}
}   // namespace f4m_141e015c0

// @f4 0x142b0e8e0
// `dynamic initializer for 'hclSkinOperatorTypeInfo''   hclskinoperatorreflection.cpp:179
namespace f4m_142b0e8f0 {
extern const void* hclSkinOperatorTypeInfo_f;
extern const void* DAT_1465732f8;
extern void (*DAT_146573300)();
extern void (*DAT_146573308)();
extern void* DAT_146573310;
extern unsigned __int64 DAT_146573318;
extern char DAT_142ddfe60[];
extern char DAT_142e8ca60[];
void* getVtablehclSkinOperator();
void finishLoadedObjecthclSkinOperator();
void cleanupLoadedObjecthclSkinOperator_f();

void init_hclSkinOperatorTypeInfo()
{
	void* pResult = getVtablehclSkinOperator();
	hclSkinOperatorTypeInfo_f = DAT_142ddfe60;
	DAT_1465732f8 = DAT_142e8ca60;
	DAT_146573300 = finishLoadedObjecthclSkinOperator;
	DAT_146573308 = cleanupLoadedObjecthclSkinOperator_f;
	DAT_146573310 = pResult;
	DAT_146573318 = 0x78;
}
}   // namespace f4m_142b0e8f0
