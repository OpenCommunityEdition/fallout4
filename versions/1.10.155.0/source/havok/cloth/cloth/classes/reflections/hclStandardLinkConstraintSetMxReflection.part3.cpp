#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02650
// hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx   hclstandardlinkconstraintsetmx.h:99
namespace f4m_141e02660 {
// The default constructor of hclStandardLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02660 {
    NameString_141e02660() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02660   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx();
    virtual ~hclStandardLinkConstraintSetMx();
};

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx()
{
    type = 13;
}
}   // namespace f4m_141e02660
