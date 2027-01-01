#include "f4_common.h"
#include <new>

// @f4 0x141dfe4a0
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator   hclobjectspacemeshmeshdeformpoperatorreflection.cpp:72
namespace f4m_141dfe4b0 {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator_f: finishes a loaded hclObjectSpaceMeshMeshDeformPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe4b0 {
    NameString_141dfe4b0(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe4b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 30; }
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceMeshMeshDeformPOperator(a_flag);
}
}   // namespace f4m_141dfe4b0

// @f4 0x141dfe4f0
// getVtablehclObjectSpaceMeshMeshDeformPOperator   hclobjectspacemeshmeshdeformpoperatorreflection.cpp:82
namespace f4m_141dfe500 {
// getVtablehclObjectSpaceMeshMeshDeformPOperator_f: returns the vtable of hclObjectSpaceMeshMeshDeformPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe500 {
    NameString_141dfe500(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe500 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPOperator_f()
{
    uint64_t buffer[26];
    hclObjectSpaceMeshMeshDeformPOperator* object = ::new (buffer) hclObjectSpaceMeshMeshDeformPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe500
