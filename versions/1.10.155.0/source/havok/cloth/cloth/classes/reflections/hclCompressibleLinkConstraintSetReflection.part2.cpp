#include "f4_common.h"
#include <new>

// @f4 0x141dfa3a0
// finishLoadedObjecthclCompressibleLinkConstraintSet   hclcompressiblelinkconstraintsetreflection.cpp:119
namespace f4m_141dfa3b0 {
// finishLoadedObjecthclCompressibleLinkConstraintSet_f: finishes a loaded hclCompressibleLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa3b0 {
    NameString_141dfa3b0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141dfa3b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 20; }
    virtual ~hclCompressibleLinkConstraintSet();
};

void finishLoadedObjecthclCompressibleLinkConstraintSet_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclCompressibleLinkConstraintSet(a_flag);
}
}   // namespace f4m_141dfa3b0

// @f4 0x141dfa3f0
// getVtablehclCompressibleLinkConstraintSet   hclcompressiblelinkconstraintsetreflection.cpp:129
namespace f4m_141dfa400 {
// getVtablehclCompressibleLinkConstraintSet_f: returns the vtable of hclCompressibleLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa400 {
    NameString_141dfa400(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141dfa400 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclCompressibleLinkConstraintSet();
};

const void* getVtablehclCompressibleLinkConstraintSet_f()
{
    uint64_t buffer[5];
    hclCompressibleLinkConstraintSet* object = ::new (buffer) hclCompressibleLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfa400
