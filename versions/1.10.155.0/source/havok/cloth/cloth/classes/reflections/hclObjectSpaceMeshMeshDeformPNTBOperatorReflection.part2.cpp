#include "f4_common.h"
#include <new>

// @f4 0x141dfdba0
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:72
namespace f4m_141dfdbb0 {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f: finishes a loaded hclObjectSpaceMeshMeshDeformPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfdbb0 {
    NameString_141dfdbb0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfdbb0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 33; }
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceMeshMeshDeformPNTBOperator(a_flag);
}
}   // namespace f4m_141dfdbb0

// @f4 0x141dfdbf0
// getVtablehclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:82
namespace f4m_141dfdc00 {
// getVtablehclObjectSpaceMeshMeshDeformPNTBOperator_f: returns the vtable of hclObjectSpaceMeshMeshDeformPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfdc00 {
    NameString_141dfdc00(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfdc00 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator_f()
{
    uint64_t buffer[26];
    hclObjectSpaceMeshMeshDeformPNTBOperator* object = ::new (buffer) hclObjectSpaceMeshMeshDeformPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfdc00
