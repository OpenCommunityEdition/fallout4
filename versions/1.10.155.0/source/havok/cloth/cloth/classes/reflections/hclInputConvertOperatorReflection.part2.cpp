#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141dfbdf0
// finishLoadedObjecthclInputConvertOperator   hclinputconvertoperatorreflection.cpp:72
namespace f4m_141dfbe00 {
// finishLoadedObjecthclInputConvertOperator_f: finishes a loaded hclInputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbe00 {
    NameString_141dfbe00(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfbe00 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 14; }
    virtual ~hclInputConvertOperator();
};

void finishLoadedObjecthclInputConvertOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclInputConvertOperator(a_flag);
}
}   // namespace f4m_141dfbe00

// @f4 0x141dfbe40
// getVtablehclInputConvertOperator   hclinputconvertoperatorreflection.cpp:82
namespace f4m_141dfbe50 {
// getVtablehclInputConvertOperator_f: returns the vtable of hclInputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbe50 {
    NameString_141dfbe50(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfbe50 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclInputConvertOperator();
};

const void* getVtablehclInputConvertOperator_f()
{
    uint64_t buffer[12];
    hclInputConvertOperator* object = ::new (buffer) hclInputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfbe50
