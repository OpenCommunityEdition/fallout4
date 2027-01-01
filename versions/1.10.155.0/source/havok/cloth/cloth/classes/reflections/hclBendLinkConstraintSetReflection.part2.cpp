#include "f4_common.h"
#include <new>

// @f4 0x141df43c0
// finishLoadedObjecthclBendLinkConstraintSet   hclbendlinkconstraintsetreflection.cpp:120
namespace f4m_141df43d0 {
// finishLoadedObjecthclBendLinkConstraintSet_f: finishes a loaded hclBendLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df43d0 {
    NameString_141df43d0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df43d0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 3; }
    virtual ~hclBendLinkConstraintSet();
};

void finishLoadedObjecthclBendLinkConstraintSet_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendLinkConstraintSet(a_flag);
}
}   // namespace f4m_141df43d0
