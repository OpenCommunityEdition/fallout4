#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
namespace hkcdDynamicTree { struct AnisotropicMetric; struct Codec32; struct CodecInt16; struct CodecRawUint; struct CodecRawUlong; template <int GROWTH, class METRIC, class NODE> struct DynamicStorage; }

namespace hkcdDynamicTree {

template <int GROWTH, class METRIC, class NODE>
struct DynamicStorage : public hkcdDynamicTree::AnisotropicMetric {
    typedef hkcdDynamicTree::AnisotropicMetric Metric;
    typedef NODE Node;
    typedef typename NODE::Index Index;
    typedef typename NODE::PackAabb PackAabb;
    typedef typename NODE::PackAabb RawAabb;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage);
    DynamicStorage(hkFinishLoadedObjectFlag f) : m_nodes(f) {}
    DynamicStorage() { m_firstFree = 0; }
    NODE *getNodesBuffer() { return m_nodes.begin(); }
    const NODE *getNodesBuffer() const { return m_nodes.begin(); }
    int getNodeCapacity() const { return m_nodes.getSize(); }
    void exchange(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, NODE> &other) {
        m_nodes.swap(other.m_nodes);
        const Index firstFree = m_firstFree;
        m_firstFree = other.m_firstFree;
        other.m_firstFree = firstFree;
    }
    void releaseAll() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }
    typename NODE::Index getFirstFreeNode() const { return m_firstFree; }
    typename NODE::Index getNextFreeNode(typename NODE::Index) const;
    hkResult reserveLeaves(int numAdditionalLeaves) { return reserveNodes(numAdditionalLeaves * 2); }
    hkResult reserveNodes(int numAdditionalNodes) {
        if (numAdditionalNodes) {
            // The first node is not used: an index of 0 is no node.
            int first = m_nodes.getSize();
            if (first < 1) {
                first = 1;
            }
            if (m_nodes.reserve(m_nodes.getSize() + numAdditionalNodes + 1) != HK_SUCCESS) {
                return HK_FAILURE;
            }
            const int numOld = m_nodes.getSize();
            m_nodes.expandBy(m_nodes.getCapacity() - m_nodes.getSize());
            hkString::memSet(&m_nodes[numOld], 0, (m_nodes.getSize() - numOld) * sizeof(NODE));
            const int last = m_nodes.getSize() - 1;
            for (int i = first; i <= last; ++i) {
                reinterpret_cast<Index &>(m_nodes[i]) = static_cast<Index>(i < last ? i + 1 : m_firstFree);
            }
            m_firstFree = static_cast<Index>(first);
        }
        return HK_SUCCESS;
    }
    typename NODE::Index allocateNode() {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        const Index node = m_firstFree;
        m_firstFree = reinterpret_cast<const Index &>(m_nodes[static_cast<int>(node)]);
        return node;
    }
    typename NODE::Index tryAllocateNode(hkResult &res) {
        if (!m_firstFree) {
            res = reserveNodes(1);
            if (res != HK_SUCCESS) {
                return 0;
            }
        } else {
            res = HK_SUCCESS;
        }
        const Index node = m_firstFree;
        m_firstFree = reinterpret_cast<const Index &>(m_nodes[static_cast<int>(node)]);
        return node;
    }
    void releaseNode(typename NODE::Index node) {
        reinterpret_cast<Index &>(m_nodes[static_cast<int>(node)]) = m_firstFree;
        m_firstFree = node;
    }
    static const hkInternalClassMember Members[];
    hkArray<NODE, hkContainerHeapAllocator> m_nodes;
    typename NODE::Index m_firstFree;
};

template <class NODE>
struct DefaultDynamicStorage : public hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, NODE> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultDynamicStorage);
    DefaultDynamicStorage(hkFinishLoadedObjectFlag f) : DynamicStorage<0, AnisotropicMetric, NODE>(f) {}
    DefaultDynamicStorage() {}
    static const hkInternalClassMember Members[];
};

struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStoragePtr);
    DynamicStoragePtr(hkFinishLoadedObjectFlag flag) : DefaultDynamicStorage<CodecRawUlong>(flag) {}
    DynamicStoragePtr() {}
    static const hkInternalClassMember Members[];
};

struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage32);
    DynamicStorage32(hkFinishLoadedObjectFlag flag) : DefaultDynamicStorage<CodecRawUint>(flag) {}
    DynamicStorage32() {}
    static const hkInternalClassMember Members[];
};

struct DynamicStorage16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorage16);
    DynamicStorage16(hkFinishLoadedObjectFlag flag) : DefaultDynamicStorage<Codec32>(flag) {}
    DynamicStorage16() {}
    static const hkInternalClassMember Members[];
};

struct DynamicStorageInt16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicStorageInt16);
    DynamicStorageInt16(hkFinishLoadedObjectFlag flag) : DefaultDynamicStorage<CodecInt16>(flag) {}
    DynamicStorageInt16() {}
    static const hkInternalClassMember Members[];
};

}  // namespace hkcdDynamicTree
