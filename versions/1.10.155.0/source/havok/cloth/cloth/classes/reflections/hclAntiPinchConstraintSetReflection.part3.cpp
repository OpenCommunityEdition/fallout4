#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df3fb0
// hclAntiPinchConstraintSet::hclAntiPinchConstraintSet   hclantipinchconstraintset.h:159
namespace f4m_141df3fc0 {
// The default constructor of hclAntiPinchConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df3fc0 {
    NameString_141df3fc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df3fc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
};

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet()
{
    type = 19;
}
}   // namespace f4m_141df3fc0

// @f4 0x141df3ff0
// hclConstraintSet::hclConstraintSet   hclconstraintset.h:133
namespace f4m_141df4000 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
};
extern void* DAT_142e842b8[];
void hkStringPtr_ctor(void* apThis);

Object* hclConstraintSet_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df4000
