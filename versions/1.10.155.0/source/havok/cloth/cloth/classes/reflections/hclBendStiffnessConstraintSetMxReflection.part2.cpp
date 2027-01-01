#include "f4_common.h"
#include <new>

// @f4 0x141df5100
// finishLoadedObjecthclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmxreflection.cpp:189
namespace f4m_141df5110 {
// finishLoadedObjecthclBendStiffnessConstraintSetMx_f: finishes a loaded hclBendStiffnessConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5110 {
    NameString_141df5110(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df5110 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 16; }
    virtual ~hclBendStiffnessConstraintSetMx();
};

void finishLoadedObjecthclBendStiffnessConstraintSetMx_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendStiffnessConstraintSetMx(a_flag);
}
}   // namespace f4m_141df5110
