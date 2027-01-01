#include "f4_common.h"


// @f4 0x141df5bd0
// hclBonePlanesConstraintSet::hclBonePlanesConstraintSet   hclboneplanesconstraintset.h:96
namespace f4m_141df5be0 {
// The default constructor of hclBonePlanesConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5be0 {
    NameString_141df5be0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df5be0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    hclBonePlanesConstraintSet();
    virtual ~hclBonePlanesConstraintSet();
};

hclBonePlanesConstraintSet::hclBonePlanesConstraintSet()
{
    type = 10;
}
}   // namespace f4m_141df5be0
