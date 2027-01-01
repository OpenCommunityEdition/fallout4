#include "f4_common.h"


// @f4 0x141df56e0
// hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator   hclblendsomeverticesoperator.h:128
namespace f4m_141df56f0 {
// The default constructor of hclBlendSomeVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df56f0 {
    NameString_141df56f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df56f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator();
    virtual ~hclBlendSomeVerticesOperator();
};

hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator()
{
    type = 10;
}
}   // namespace f4m_141df56f0

// @f4 0x141df5720
// hclOperator::hclOperator   hcloperator.h:79
namespace f4m_141df5730 {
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
extern void* DAT_142e858f8[];
void hkStringPtr_ctor(void* apThis);

Object* hclOperator_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df5730
