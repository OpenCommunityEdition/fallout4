#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa870
// hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmx.h:101
namespace f4m_141dfa880 {
// The default constructor of hclCompressibleLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa880 {
    NameString_141dfa880() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa880   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx();
    virtual ~hclCompressibleLinkConstraintSetMx();
};

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx()
{
    type = 21;
}
}   // namespace f4m_141dfa880
