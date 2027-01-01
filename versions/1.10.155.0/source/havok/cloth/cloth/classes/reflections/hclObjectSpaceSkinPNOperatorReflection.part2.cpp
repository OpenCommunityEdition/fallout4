#include "f4_common.h"
#include <new>

// @f4 0x141dfe930
// finishLoadedObjecthclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperatorreflection.cpp:72
namespace f4m_141dfe940 {
// finishLoadedObjecthclObjectSpaceSkinPNOperator_f: finishes a loaded hclObjectSpaceSkinPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe940 {
    NameString_141dfe940(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe940 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 23; }
    virtual ~hclObjectSpaceSkinPNOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNOperator(a_flag);
}
}   // namespace f4m_141dfe940

// @f4 0x141dfe980
// getVtablehclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperatorreflection.cpp:82
namespace f4m_141dfe990 {
// getVtablehclObjectSpaceSkinPNOperator_f: returns the vtable of hclObjectSpaceSkinPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe990 {
    NameString_141dfe990(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe990 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNOperator();
};

const void* getVtablehclObjectSpaceSkinPNOperator_f()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNOperator* object = ::new (buffer) hclObjectSpaceSkinPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe990
