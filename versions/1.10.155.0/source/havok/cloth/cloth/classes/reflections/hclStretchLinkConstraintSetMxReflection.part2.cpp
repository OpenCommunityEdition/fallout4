#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e032e0
// finishLoadedObjecthclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:168
namespace f4m_141e032f0 {
extern "C" void hkStringPtr_ctor(void* p);

// src: RTTI (vtable of the cloth constraint-set base)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual void update() {}
    uint64_t m_padding;
};

// src: RTTI (secondary base of the stretch-link constraint set)
class EmptyBase {
public:
    EmptyBase() { hkStringPtr_ctor(this); }
    uint64_t m_padding;
};

// src: RTTI (stretch-link constraint set with per-link maximums)
class hclStretchLinkConstraintSetMx : public hclConstraintSet, public EmptyBase {
public:
    hclStretchLinkConstraintSetMx();
    virtual void update() {}
    uint32_t m_linkCount;
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() {
    m_linkCount = 15;
}

// src: RTTI (in-place construction of an hclStretchLinkConstraintSetMx)
void finishLoadedObjecthclStretchLinkConstraintSetMx_f(hclStretchLinkConstraintSetMx* p) {
    if (!p) return;
    new (p) hclStretchLinkConstraintSetMx();
}
}   // namespace f4m_141e032f0

// @f4 0x141e033c0
// hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmx.h:96
namespace f4m_141e033d0 {
// The default constructor of hclStretchLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e033d0 {
    NameString_141e033d0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e033d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStretchLinkConstraintSetMx();
    virtual ~hclStretchLinkConstraintSetMx();
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx()
{
    type = 15;
}
}   // namespace f4m_141e033d0
