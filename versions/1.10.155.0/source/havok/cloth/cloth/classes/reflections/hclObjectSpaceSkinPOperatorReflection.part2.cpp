#include "f4_common.h"
#include <new>

// @f4 0x141dff0d0
// finishLoadedObjecthclObjectSpaceSkinPOperator   hclobjectspaceskinpoperatorreflection.cpp:72
namespace f4m_141dff0e0 {
// finishLoadedObjecthclObjectSpaceSkinPOperator_f: finishes a loaded hclObjectSpaceSkinPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff0e0 {
    NameString_141dff0e0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff0e0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 22; }
    virtual ~hclObjectSpaceSkinPOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPOperator(a_flag);
}
}   // namespace f4m_141dff0e0

// @f4 0x141dff120
// getVtablehclObjectSpaceSkinPOperator   hclobjectspaceskinpoperatorreflection.cpp:82
namespace f4m_141dff130 {
// getVtablehclObjectSpaceSkinPOperator_f: returns the vtable of hclObjectSpaceSkinPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff130 {
    NameString_141dff130(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff130 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPOperator();
};

const void* getVtablehclObjectSpaceSkinPOperator_f()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPOperator* object = ::new (buffer) hclObjectSpaceSkinPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dff130
