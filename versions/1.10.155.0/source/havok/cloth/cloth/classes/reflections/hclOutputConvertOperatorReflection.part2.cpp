#include "f4_common.h"
#include <new>

// @f4 0x141dff260
// finishLoadedObjecthclOutputConvertOperator   hcloutputconvertoperatorreflection.cpp:72
namespace f4m_141dff270 {
// finishLoadedObjecthclOutputConvertOperator_f: finishes a loaded hclOutputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff270 {
    NameString_141dff270(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff270 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 15; }
    virtual ~hclOutputConvertOperator();
};

void finishLoadedObjecthclOutputConvertOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclOutputConvertOperator(a_flag);
}
}   // namespace f4m_141dff270

// @f4 0x141dff2b0
// getVtablehclOutputConvertOperator   hcloutputconvertoperatorreflection.cpp:82
namespace f4m_141dff2c0 {
// getVtablehclOutputConvertOperator_f: returns the vtable of hclOutputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff2c0 {
    NameString_141dff2c0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff2c0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclOutputConvertOperator();
};

const void* getVtablehclOutputConvertOperator_f()
{
    uint64_t buffer[12];
    hclOutputConvertOperator* object = ::new (buffer) hclOutputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dff2c0
