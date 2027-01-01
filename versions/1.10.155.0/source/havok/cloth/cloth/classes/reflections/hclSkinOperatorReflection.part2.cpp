#include "f4_common.h"
#include <new>

// @f4 0x141e01500
// finishLoadedObjecthclSkinOperator   hclskinoperatorreflection.cpp:147
namespace f4m_141e01510 {
// finishLoadedObjecthclSkinOperator_f: finishes a loaded hclSkinOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01510 {
    NameString_141e01510(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01510 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 8; }
    virtual ~hclSkinOperator();
};

void finishLoadedObjecthclSkinOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSkinOperator(a_flag);
}
}   // namespace f4m_141e01510

// @f4 0x141e01550
// getVtablehclSkinOperator   hclskinoperatorreflection.cpp:157
namespace f4m_141e01560 {
// getVtablehclSkinOperator_f: returns the vtable of hclSkinOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01560 {
    NameString_141e01560(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01560 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSkinOperator();
};

const void* getVtablehclSkinOperator_f()
{
    uint64_t buffer[16];
    hclSkinOperator* object = ::new (buffer) hclSkinOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e01560
