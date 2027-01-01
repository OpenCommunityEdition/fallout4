#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4dc0
// hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet   hclbendstiffnessconstraintset.h:103
namespace f4m_141df4dd0 {
// The default constructor of hclBendStiffnessConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4dd0 {
    NameString_141df4dd0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4dd0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet();
    virtual ~hclBendStiffnessConstraintSet();
};

hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet()
{
    type = 4;
}
}   // namespace f4m_141df4dd0
