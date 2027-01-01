#include "f4_common.h"
#include <new>

// @f4 0x141e012a0
// finishLoadedObjecthclSimulateOperator   hclsimulateoperatorreflection.cpp:71
namespace f4m_141e012b0 {
// finishLoadedObjecthclSimulateOperator_f: finishes a loaded hclSimulateOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e012b0 {
    NameString_141e012b0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e012b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 1; }
    virtual ~hclSimulateOperator();
};

void finishLoadedObjecthclSimulateOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSimulateOperator(a_flag);
}
}   // namespace f4m_141e012b0

// @f4 0x141e012f0
// getVtablehclSimulateOperator   hclsimulateoperatorreflection.cpp:81
namespace f4m_141e01300 {
// getVtablehclSimulateOperator_f: returns the vtable of hclSimulateOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01300 {
    NameString_141e01300(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01300 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimulateOperator();
};

const void* getVtablehclSimulateOperator_f()
{
    uint64_t buffer[10];
    hclSimulateOperator* object = ::new (buffer) hclSimulateOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e01300
