#include "f4_common.h"
#include <new>

// @f4 0x141dfc310
// finishLoadedObjecthclMeshBoneDeformOperator   hclmeshbonedeformoperatorreflection.cpp:120
namespace f4m_141dfc320 {
// finishLoadedObjecthclMeshBoneDeformOperator_f: finishes a loaded hclMeshBoneDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc320 {
    NameString_141dfc320(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc320 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 16; }
    virtual ~hclMeshBoneDeformOperator();
};

void finishLoadedObjecthclMeshBoneDeformOperator_f(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclMeshBoneDeformOperator(a_flag);
}
}   // namespace f4m_141dfc320

// @f4 0x141dfc360
// getVtablehclMeshBoneDeformOperator   hclmeshbonedeformoperatorreflection.cpp:130
namespace f4m_141dfc370 {
// getVtablehclMeshBoneDeformOperator_f: returns the vtable of hclMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc370 {
    NameString_141dfc370(uint32_t a_flag) { hkStringPtr_ctor(a_flag); }

    void hkStringPtr_ctor(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc370 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshBoneDeformOperator();
};

const void* getVtablehclMeshBoneDeformOperator_f()
{
    uint64_t buffer[10];
    hclMeshBoneDeformOperator* object = ::new (buffer) hclMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfc370
