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

// @f4 0x141e00e90
// hclSimpleMeshBoneDeformOperator::~hclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperator.h:35
namespace f4m_141e00ea0 {
// Reference: saved FNV hkxsparselyanimatedenumclass.cpp array teardown; target allocator helper adapted from task-0828.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable sequence hclObjectSpaceSkinOperator -> hclOperator -> hkBaseObject.
struct BaseMember {void* field0;void hkStringPtr_dtor();};
struct hclOperator:hkBaseObject {void* field8;BaseMember member;void* field18;virtual ~hclOperator(){member.hkStringPtr_dtor();}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28,field30,field38;};
// src: original RTTI vtable symbols hclSimpleMeshBoneDeformOperator, hclOperator, hkBaseObject.
struct hclSimpleMeshBoneDeformOperator:hclOperator {void* field20;Array<int> indices;Array<Entry> entries;virtual ~hclSimpleMeshBoneDeformOperator();};
hclSimpleMeshBoneDeformOperator::~hclSimpleMeshBoneDeformOperator(){entries.Clear(hkContainerHeapAllocator_s_alloc);indices.Clear(hkContainerHeapAllocator_s_alloc);}
}   // namespace f4m_141e00ea0
