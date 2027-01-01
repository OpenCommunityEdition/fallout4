#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02220
// hclStandardLinkConstraintSet::hclStandardLinkConstraintSet   hclstandardlinkconstraintset.h:86
namespace f4m_141e02230 {
// The default constructor of hclStandardLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02230 {
    NameString_141e02230() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02230   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet();
    virtual ~hclStandardLinkConstraintSet();
};

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet()
{
    type = 1;
}
}   // namespace f4m_141e02230
