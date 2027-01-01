#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb6d0
// hclCopyVerticesOperator::hclCopyVerticesOperator   hclcopyverticesoperator.h:119
namespace f4m_141dfb6e0 {
// The default constructor of hclCopyVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb6e0 {
    NameString_141dfb6e0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfb6e0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
};

hclCopyVerticesOperator::hclCopyVerticesOperator()
{
    type = 4;
}
}   // namespace f4m_141dfb6e0
