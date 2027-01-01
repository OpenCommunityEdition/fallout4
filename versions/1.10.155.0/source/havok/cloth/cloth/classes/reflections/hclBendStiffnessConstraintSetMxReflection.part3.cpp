#include "f4_common.h"


// @f4 0x141df51e0
// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmx.h:126
namespace f4m_141df51f0 {
// The default constructor of hclBendStiffnessConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df51f0 {
    NameString_141df51f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df51f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx();
    virtual ~hclBendStiffnessConstraintSetMx();
};

hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx()
{
    type = 16;
}
}   // namespace f4m_141df51f0
