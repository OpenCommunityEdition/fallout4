#include "f4_common.h"
#include <new>

// @f4 0x141dfe030
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:72
namespace f4m_141dfe040 {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f: finishes a loaded hclObjectSpaceMeshMeshDeformPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe040 {
    NameString_141dfe040(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe040 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 32; }
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceMeshMeshDeformPNTOperator(a_flag);
}
}   // namespace f4m_141dfe040

// @f4 0x141dfe080
// getVtablehclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:82
namespace f4m_141dfe090 {
// getVtablehclObjectSpaceMeshMeshDeformPNTOperator_f: returns the vtable of hclObjectSpaceMeshMeshDeformPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe090 {
    NameString_141dfe090(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe090 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPNTOperator_f()
{
    uint64_t buffer[26];
    hclObjectSpaceMeshMeshDeformPNTOperator* object = ::new (buffer) hclObjectSpaceMeshMeshDeformPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe090
