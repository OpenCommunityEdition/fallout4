#include "f4_common.h"
#include <new>

// @f4 0x141df7850
// finishLoadedObjecthclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperatorreflection.cpp:72
namespace f4m_141df7860 {
// finishLoadedObjecthclBoneSpaceSkinPNOperator_f: finishes a loaded hclBoneSpaceSkinPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7860 {
    NameString_141df7860(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df7860 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 19; }
    virtual ~hclBoneSpaceSkinPNOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceSkinPNOperator(a_flag);
}
}   // namespace f4m_141df7860

// @f4 0x141df78a0
// getVtablehclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperatorreflection.cpp:82
namespace f4m_141df78b0 {
// getVtablehclBoneSpaceSkinPNOperator_f: returns the vtable of hclBoneSpaceSkinPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df78b0 {
    NameString_141df78b0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df78b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNOperator();
};

const void* getVtablehclBoneSpaceSkinPNOperator_f()
{
    uint64_t buffer[22];
    hclBoneSpaceSkinPNOperator* object = ::new (buffer) hclBoneSpaceSkinPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df78b0
