#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141e04550
// finishLoadedObjecthclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperatorreflection.cpp:128
namespace f4m_141e04560 {
// finishLoadedObjecthclUpdateSomeVertexFramesOperator_f: finishes a loaded hclUpdateSomeVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04560 {
    NameString_141e04560(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e04560 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 13; }
    virtual ~hclUpdateSomeVertexFramesOperator();
};

void finishLoadedObjecthclUpdateSomeVertexFramesOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclUpdateSomeVertexFramesOperator(a_flag);
}
}   // namespace f4m_141e04560

// @f4 0x141e045a0
// getVtablehclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperatorreflection.cpp:138
namespace f4m_141e045b0 {
// getVtablehclUpdateSomeVertexFramesOperator_f: returns the vtable of hclUpdateSomeVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e045b0 {
    NameString_141e045b0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e045b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateSomeVertexFramesOperator();
};

const void* getVtablehclUpdateSomeVertexFramesOperator_f()
{
    uint64_t buffer[24];
    hclUpdateSomeVertexFramesOperator* object = ::new (buffer) hclUpdateSomeVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e045b0
