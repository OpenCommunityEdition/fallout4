#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141e040d0
// finishLoadedObjecthclUpdateAllVertexFramesOperator   hclupdateallvertexframesoperatorreflection.cpp:77
namespace f4m_141e040e0 {
// finishLoadedObjecthclUpdateAllVertexFramesOperator_f: finishes a loaded hclUpdateAllVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e040e0 {
    NameString_141e040e0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e040e0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 12; }
    virtual ~hclUpdateAllVertexFramesOperator();
};

void finishLoadedObjecthclUpdateAllVertexFramesOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclUpdateAllVertexFramesOperator(a_flag);
}
}   // namespace f4m_141e040e0

// @f4 0x141e04120
// getVtablehclUpdateAllVertexFramesOperator   hclupdateallvertexframesoperatorreflection.cpp:87
namespace f4m_141e04130 {
// getVtablehclUpdateAllVertexFramesOperator_f: returns the vtable of hclUpdateAllVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04130 {
    NameString_141e04130(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e04130 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateAllVertexFramesOperator();
};

const void* getVtablehclUpdateAllVertexFramesOperator_f()
{
    uint64_t buffer[18];
    hclUpdateAllVertexFramesOperator* object = ::new (buffer) hclUpdateAllVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e04130
