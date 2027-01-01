#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141dfba60
// finishLoadedObjecthclGatherSomeVerticesOperator   hclgathersomeverticesoperatorreflection.cpp:119
namespace f4m_141dfba70 {
// finishLoadedObjecthclGatherSomeVerticesOperator_f: finishes a loaded hclGatherSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfba70 {
    NameString_141dfba70(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfba70 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    hclGatherSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 3; }
    virtual ~hclGatherSomeVerticesOperator();
};

void finishLoadedObjecthclGatherSomeVerticesOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclGatherSomeVerticesOperator(a_flag);
}
}   // namespace f4m_141dfba70
