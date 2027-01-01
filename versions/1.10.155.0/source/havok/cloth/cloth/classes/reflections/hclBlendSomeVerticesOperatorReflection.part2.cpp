#include "f4_common.h"
#include <new>

// @f4 0x141df5620
// finishLoadedObjecthclBlendSomeVerticesOperator   hclblendsomeverticesoperatorreflection.cpp:135
namespace f4m_141df5630 {
// finishLoadedObjecthclBlendSomeVerticesOperator_f: finishes a loaded hclBlendSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5630 {
    NameString_141df5630(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5630 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 10; }
    virtual ~hclBlendSomeVerticesOperator();
};

void finishLoadedObjecthclBlendSomeVerticesOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBlendSomeVerticesOperator(a_flag);
}
}   // namespace f4m_141df5630
