#include "f4_common.h"
#include <new>

// @f4 0x141e02170
// finishLoadedObjecthclStandardLinkConstraintSet   hclstandardlinkconstraintsetreflection.cpp:118
namespace f4m_141e02180 {
// finishLoadedObjecthclStandardLinkConstraintSet_f: finishes a loaded hclStandardLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02180 {
    NameString_141e02180(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02180 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 1; }
    virtual ~hclStandardLinkConstraintSet();
};

void finishLoadedObjecthclStandardLinkConstraintSet_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclStandardLinkConstraintSet(a_flag);
}
}   // namespace f4m_141e02180

// @f4 0x141e021c0
// getVtablehclStandardLinkConstraintSet   hclstandardlinkconstraintsetreflection.cpp:128
namespace f4m_141e021d0 {
// getVtablehclStandardLinkConstraintSet_f: returns the vtable of hclStandardLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e021d0 {
    NameString_141e021d0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e021d0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStandardLinkConstraintSet();
};

const void* getVtablehclStandardLinkConstraintSet_f()
{
    uint64_t buffer[5];
    hclStandardLinkConstraintSet* object = ::new (buffer) hclStandardLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e021d0
