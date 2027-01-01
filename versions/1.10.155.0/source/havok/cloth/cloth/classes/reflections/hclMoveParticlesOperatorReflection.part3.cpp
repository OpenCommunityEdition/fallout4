#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfcbb0
// hclMoveParticlesOperator::hclMoveParticlesOperator   hclmoveparticlesoperator.h:109
namespace f4m_141dfcbc0 {
// The default constructor of hclMoveParticlesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (11).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfcbc0 {
    NameString_141dfcbc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfcbc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator();
    virtual ~hclMoveParticlesOperator();
};

hclMoveParticlesOperator::hclMoveParticlesOperator()
{
    type = 11;
}
}   // namespace f4m_141dfcbc0
