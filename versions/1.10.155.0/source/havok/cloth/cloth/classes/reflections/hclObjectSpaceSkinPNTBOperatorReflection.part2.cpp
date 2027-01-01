#include "f4_common.h"
#include <new>

// @f4 0x141dfedb0
// finishLoadedObjecthclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperatorreflection.cpp:72
namespace f4m_141dfedc0 {
// finishLoadedObjecthclObjectSpaceSkinPNTBOperator_f: finishes a loaded hclObjectSpaceSkinPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfedc0 {
    NameString_141dfedc0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfedc0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 25; }
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNTBOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNTBOperator(a_flag);
}
}   // namespace f4m_141dfedc0

// @f4 0x141dfee00
// getVtablehclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperatorreflection.cpp:82
namespace f4m_141dfee10 {
// getVtablehclObjectSpaceSkinPNTBOperator_f: returns the vtable of hclObjectSpaceSkinPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfee10 {
    NameString_141dfee10(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfee10 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

const void* getVtablehclObjectSpaceSkinPNTBOperator_f()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNTBOperator* object = ::new (buffer) hclObjectSpaceSkinPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfee10
