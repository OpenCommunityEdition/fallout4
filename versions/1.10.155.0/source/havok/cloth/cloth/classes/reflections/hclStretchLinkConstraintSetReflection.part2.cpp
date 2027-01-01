#include "f4_common.h"
#include <new>

// @f4 0x141e02e90
// finishLoadedObjecthclStretchLinkConstraintSet   hclstretchlinkconstraintsetreflection.cpp:118
namespace f4m_141e02ea0 {
// finishLoadedObjecthclStretchLinkConstraintSet_f: finishes a loaded hclStretchLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02ea0 {
    NameString_141e02ea0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02ea0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 2; }
    virtual ~hclStretchLinkConstraintSet();
};

void finishLoadedObjecthclStretchLinkConstraintSet_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclStretchLinkConstraintSet(a_flag);
}
}   // namespace f4m_141e02ea0

// @f4 0x141e02ee0
// getVtablehclStretchLinkConstraintSet   hclstretchlinkconstraintsetreflection.cpp:128
namespace f4m_141e02ef0 {
// getVtablehclStretchLinkConstraintSet_f: returns the vtable of hclStretchLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02ef0 {
    NameString_141e02ef0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02ef0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStretchLinkConstraintSet();
};

const void* getVtablehclStretchLinkConstraintSet_f()
{
    uint64_t buffer[5];
    hclStretchLinkConstraintSet* object = ::new (buffer) hclStretchLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e02ef0
