#include "f4_common.h"
#include <new>

// @f4 0x141df6f40
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:72
namespace f4m_141df6f50 {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f: finishes a loaded hclBoneSpaceMeshMeshDeformPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6f50 {
    NameString_141df6f50(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df6f50 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 28; }
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceMeshMeshDeformPNTOperator(a_flag);
}
}   // namespace f4m_141df6f50

// @f4 0x141df6f90
// getVtablehclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:82
namespace f4m_141df6fa0 {
// getVtablehclBoneSpaceMeshMeshDeformPNTOperator_f: returns the vtable of hclBoneSpaceMeshMeshDeformPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6fa0 {
    NameString_141df6fa0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df6fa0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPNTOperator_f()
{
    uint64_t buffer[24];
    hclBoneSpaceMeshMeshDeformPNTOperator* object = ::new (buffer) hclBoneSpaceMeshMeshDeformPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df6fa0
