#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1419810c0
// hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::operator=   hkarray.inl:583
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419810d0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1419810d0); algorithm per Havok 2014.1 SDK Common/Base/Container/Array/hkArray.inl:576 (hkArray::operator=(const hkArray&); PDB line map 583-586) calling copyFromArray TypeIsClass (hkArray.inl:136). Real name hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::operator=; written as FUN_ because the shared symbol map has no name for 0x1419810d0.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;     // 0x0
        Item* m_prev;     // 0x8
        Item() {}
        Item(const Item&) {}
        Item& operator=(const Item&) { return *this; }
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];         // 0x20
        float m_scratch;    // 0x2c
        int m_refs;         // 0x30
        int m_index;        // 0x34
    };
};

typedef hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> VertexArray;
VertexArray& hkArray_op_assign(VertexArray& self, const VertexArray& a) { self = a; return self; }

}   // namespace f4m_1419810d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
