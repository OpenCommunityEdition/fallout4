#include "f4_common.h"
#include <new>

// @f4 0x141df7c60
// finishLoadedObjecthclBoneSpaceSkinPNTOperator   hclbonespaceskinpntoperatorreflection.cpp:72
namespace f4m_141df7c70 {
// finishLoadedObjecthclBoneSpaceSkinPNTOperator_f: finishes a loaded hclBoneSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7c70 {
    NameString_141df7c70(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df7c70 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 20; }
    virtual ~hclBoneSpaceSkinPNTOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNTOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceSkinPNTOperator(a_flag);
}
}   // namespace f4m_141df7c70

// @f4 0x141df7cb0
// getVtablehclBoneSpaceSkinPNTOperator   hclbonespaceskinpntoperatorreflection.cpp:82
namespace f4m_141df7cc0 {
// getVtablehclBoneSpaceSkinPNTOperator_f: returns the vtable of hclBoneSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7cc0 {
    NameString_141df7cc0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df7cc0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNTOperator();
};

const void* getVtablehclBoneSpaceSkinPNTOperator_f()
{
    uint64_t buffer[22];
    hclBoneSpaceSkinPNTOperator* object = ::new (buffer) hclBoneSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df7cc0
