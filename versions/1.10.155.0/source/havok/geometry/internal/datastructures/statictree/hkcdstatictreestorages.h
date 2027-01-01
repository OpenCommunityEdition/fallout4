#pragma once
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
namespace hkcdStaticTree { struct Codec3Axis4; struct Codec3Axis5; struct Codec3Axis6; struct CodecRaw; template <class NODE> struct DynamicStorage; }

namespace hkcdStaticTree {

template <class NODE>
struct DynamicStorage {
    typedef NODE Node;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
    DynamicStorage(hkFinishLoadedObjectFlag f) : m_nodes(f) {}
    DynamicStorage() {}
    ~DynamicStorage() {}
    void clear() { m_nodes.clear(); }
    int getNumNodes() const { return m_nodes.getSize(); }
    void reserveNodes(int numNodes) { m_nodes.setSize(numNodes); }
    void reserveLeaves(int);
    NODE *getNode(int index) { return m_nodes.begin() + index; }
    const NODE *getNode(int index, bool useCache) const { return m_nodes.begin() + index; }
    int getMemoryFootPrint(int treeSize) const;
    void shallowCopy(const hkcdStaticTree::DynamicStorage<NODE> &);
    static const hkInternalClassMember Members[];
    hkArray<NODE, hkContainerHeapAllocator> m_nodes;
};

class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage4);
    DynamicStorage4(hkFinishLoadedObjectFlag flag) : DynamicStorage<Codec3Axis4>(flag) {}
    DynamicStorage4() {}
    static const hkInternalClassMember Members[];
};

class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage5);
    DynamicStorage5(hkFinishLoadedObjectFlag flag) : DynamicStorage<Codec3Axis5>(flag) {}
    DynamicStorage5() {}
    static const hkInternalClassMember Members[];
};

class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage6);
    DynamicStorage6(hkFinishLoadedObjectFlag flag) : DynamicStorage<Codec3Axis6>(flag) {}
    DynamicStorage6() {}
    ~DynamicStorage6() {}
    static const hkInternalClassMember Members[];
};

class DynamicStorage32 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage32);
    DynamicStorage32(hkFinishLoadedObjectFlag flag) : DynamicStorage<CodecRaw>(flag) {}
    DynamicStorage32() {}
    static const hkInternalClassMember Members[];
};

}  // namespace hkcdStaticTree
