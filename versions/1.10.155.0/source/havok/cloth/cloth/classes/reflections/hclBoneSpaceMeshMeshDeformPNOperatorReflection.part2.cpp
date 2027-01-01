#include "f4_common.h"
#include <new>

// @f4 0x141df5e30
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:72
namespace f4m_141df5e40 {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f: finishes a loaded hclBoneSpaceMeshMeshDeformPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5e40 {
    NameString_141df5e40(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5e40 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 27; }
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceMeshMeshDeformPNOperator(a_flag);
}
}   // namespace f4m_141df5e40

// @f4 0x141df5e80
// getVtablehclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:82
namespace f4m_141df5e90 {
// getVtablehclBoneSpaceMeshMeshDeformPNOperator_f: returns the vtable of hclBoneSpaceMeshMeshDeformPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5e90 {
    NameString_141df5e90(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5e90 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPNOperator_f()
{
    uint64_t buffer[24];
    hclBoneSpaceMeshMeshDeformPNOperator* object = ::new (buffer) hclBoneSpaceMeshMeshDeformPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df5e90
