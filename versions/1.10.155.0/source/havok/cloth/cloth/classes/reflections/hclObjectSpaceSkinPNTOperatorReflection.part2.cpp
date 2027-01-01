#include "f4_common.h"
#include <new>

// @f4 0x141dfef40
// finishLoadedObjecthclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperatorreflection.cpp:72
namespace f4m_141dfef50 {
// finishLoadedObjecthclObjectSpaceSkinPNTOperator_f: finishes a loaded hclObjectSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfef50 {
    NameString_141dfef50(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfef50 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 24; }
    virtual ~hclObjectSpaceSkinPNTOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNTOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNTOperator(a_flag);
}
}   // namespace f4m_141dfef50

// @f4 0x141dfef90
// getVtablehclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperatorreflection.cpp:82
namespace f4m_141dfefa0 {
// getVtablehclObjectSpaceSkinPNTOperator_f: returns the vtable of hclObjectSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfefa0 {
    NameString_141dfefa0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfefa0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTOperator();
};

const void* getVtablehclObjectSpaceSkinPNTOperator_f()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNTOperator* object = ::new (buffer) hclObjectSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfefa0
