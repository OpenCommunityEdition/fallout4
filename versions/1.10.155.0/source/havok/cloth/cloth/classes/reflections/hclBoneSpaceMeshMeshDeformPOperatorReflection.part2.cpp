#include "f4_common.h"
#include <new>

// @f4 0x141df73c0
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperatorreflection.cpp:72
namespace f4m_141df73d0 {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f: finishes a loaded hclBoneSpaceMeshMeshDeformPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df73d0 {
    NameString_141df73d0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df73d0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 26; }
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceMeshMeshDeformPOperator(a_flag);
}
}   // namespace f4m_141df73d0

// @f4 0x141df7410
// getVtablehclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperatorreflection.cpp:82
namespace f4m_141df7420 {
// getVtablehclBoneSpaceMeshMeshDeformPOperator_f: returns the vtable of hclBoneSpaceMeshMeshDeformPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7420 {
    NameString_141df7420(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df7420 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPOperator_f()
{
    uint64_t buffer[24];
    hclBoneSpaceMeshMeshDeformPOperator* object = ::new (buffer) hclBoneSpaceMeshMeshDeformPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df7420
