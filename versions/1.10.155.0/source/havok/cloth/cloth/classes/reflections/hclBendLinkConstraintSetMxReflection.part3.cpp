#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4880
// hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx   hclbendlinkconstraintsetmx.h:107
namespace f4m_141df4890 {
// The default constructor of hclBendLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4890 {
    NameString_141df4890() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4890   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx();
    virtual ~hclBendLinkConstraintSetMx();
};

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx()
{
    type = 14;
}
}   // namespace f4m_141df4890
