#include "f4_common.h"
#include <new>

// @f4 0x141e00d30
// finishLoadedObjecthclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperatorreflection.cpp:120
namespace f4m_141e00d40 {
// finishLoadedObjecthclSimpleMeshBoneDeformOperator_f: finishes a loaded hclSimpleMeshBoneDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00d40 {
    NameString_141e00d40(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e00d40 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 17; }
    virtual ~hclSimpleMeshBoneDeformOperator();
};

void finishLoadedObjecthclSimpleMeshBoneDeformOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSimpleMeshBoneDeformOperator(a_flag);
}
}   // namespace f4m_141e00d40

// @f4 0x141e00d80
// getVtablehclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperatorreflection.cpp:130
namespace f4m_141e00d90 {
// getVtablehclSimpleMeshBoneDeformOperator_f: returns the vtable of hclSimpleMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00d90 {
    NameString_141e00d90(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e00d90 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimpleMeshBoneDeformOperator();
};

const void* getVtablehclSimpleMeshBoneDeformOperator_f()
{
    uint64_t buffer[10];
    hclSimpleMeshBoneDeformOperator* object = ::new (buffer) hclSimpleMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e00d90
