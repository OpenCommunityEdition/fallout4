#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkAabb16;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hknpHybridAabbTree;

template <class T, class U, class V>
class hknpHybridAabbTree {
public:
    struct Node {
        struct NodeDataType {
            T m_childIdx[2];
        };
        struct NodeLeafType {
            T m_leafArrayIdx;
            T m_leafFlg;
        };
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO isLeaf: DEPENDENT isLeaf()
        // TODO setLeafData: DEPENDENT setLeafData(T)
        // TODO setChild: DEPENDENT setChild(DEPENDENT, T)
        // TODO getChildIdx: T getChildIdx(DEPENDENT)
        // TODO m_totalNumberOfLeafs: its type differs between instantiations, such as int
        V m_volume;
        union {
            hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::NodeDataType m_nodeData;
            hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::NodeLeafType m_leafData;
        };
    };
    struct LeafData {
        V & expandOne();
        // TODO clear: DEPENDENT clear()
        // TODO invalidate: DEPENDENT invalidate(DEPENDENT)
        // TODO removeAtAndCopy: DEPENDENT removeAtAndCopy(DEPENDENT)
        // TODO addFooter: DEPENDENT addFooter()
        // TODO calcLeafAabb: DEPENDENT calcLeafAabb(V &)
        // TODO quickSortAabbs: DEPENDENT quickSortAabbs()
        // TODO incrementAge: DEPENDENT incrementAge()
        // TODO m_numAabbs: its type differs between instantiations, such as int
        T m_age;
        V m_aabbs[31];
    };
    struct PtrPair {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO PtrPair: DEPENDENT PtrPair(DEPENDENT *, DEPENDENT *)
        // TODO PtrPair: DEPENDENT PtrPair()
        // TODO m_a: its type differs between instantiations, such as ?
        // TODO m_b: its type differs between instantiations, such as ?
    };
    struct KeyPair {
        // TODO KeyPair: DEPENDENT KeyPair(T, T)
        // TODO KeyPair: DEPENDENT KeyPair()
        // TODO operator==: DEPENDENT operator==(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair &)
        T m_a;
        T m_b;
    };
    class NodeManager {
        // TODO NodeManager: DEPENDENT NodeManager()
    public:
        T pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node & node);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * newNode(T & newNodeIdx);
        // TODO deleteNode: DEPENDENT deleteNode(T)
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getNode(T idx) const;
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getNode(T idx);
        // TODO removeAt: DEPENDENT removeAt(T)
        // TODO reserve: DEPENDENT reserve(T)
        // TODO reserveFreeListBy: DEPENDENT reserveFreeListBy(T)
        // TODO clear: DEPENDENT clear()
        // TODO getNodeBufferSize: DEPENDENT getNodeBufferSize()
    private:
        hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator> m_nodes;
        hkArray<T, hkContainerHeapAllocator> m_freeList;
    };
    typedef V AabbT;
    // TODO getChild: hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getChild(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, DEPENDENT)
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getNode(T nodeIdx) const;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getRootNode() const;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * getRootNodeNonZero() const;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO hknpHybridAabbTree: DEPENDENT hknpHybridAabbTree(DEPENDENT)
    // TODO ~hknpHybridAabbTree: DEPENDENT ~hknpHybridAabbTree()
    // TODO build: DEPENDENT build(V *, T *, DEPENDENT)
    // TODO clear: DEPENDENT clear()
    // TODO fixupVolume: DEPENDENT fixupVolume(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *)
    T allocateLeafDataIdx();
    // TODO deallocateLeafDataIdx: DEPENDENT deallocateLeafDataIdx(T)
    // TODO getNumObjPerLeaf: DEPENDENT getNumObjPerLeaf()
    // TODO queryAabb: DEPENDENT queryAabb(const hknpHybridAabbTree<T, T, V> *, T, const V &, hkArray<T, hkContainerHeapAllocator> &)
    // TODO queryTreeCollision: DEPENDENT queryTreeCollision(const hknpSimulationThreadContext &, const hknpCollisionFilter *, const hknpHybridAabbTree<T, T, V> *, const hknpHybridAabbTree<T, T, V> *, hkBlockStream<hknpBodyIdPair>::Writer *, const V *)
    // TODO queryTreeCollision: DEPENDENT queryTreeCollision(const hknpHybridAabbTree<T, T, V> *, const hknpHybridAabbTree<T, T, V> *, hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator> *)
    // TODO queryAabbBatch: DEPENDENT queryAabbBatch(const hknpHybridAabbTree<T, T, V> *, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, const V *, const T *, DEPENDENT, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *, DEPENDENT)
    // TODO queryLeafWithVolumeBatch: DEPENDENT queryLeafWithVolumeBatch(const hknpHybridAabbTree<T, T, V> *, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData *, const V *, const T *, const DEPENDENT *, DEPENDENT, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *, DEPENDENT)
    // TODO leafLeafCollision: DEPENDENT leafLeafCollision(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *, DEPENDENT)
    static T queryClosestLeaf(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * root, const hknpHybridAabbTree<T, T, V> * tree, T * point, T initialDistance2);
    // TODO collectNodes: DEPENDENT collectNodes(T, const hknpHybridAabbTree<T, T, V> *, hkArray<T, hkContainerHeapAllocator> *, hkArray<T, hkContainerHeapAllocator> *)
    // TODO collectNodes: DEPENDENT collectNodes(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, const hknpHybridAabbTree<T, T, V> *, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> *, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> *)
    // TODO collectLeaves: DEPENDENT collectLeaves(T, const hknpHybridAabbTree<T, T, V> *, hkArray<T, hkContainerHeapAllocator> &)
    // TODO collectLeaves: DEPENDENT collectLeaves(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, const hknpHybridAabbTree<T, T, V> *, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> &)
    // TODO quickSortAabbs: DEPENDENT quickSortAabbs(V *, DEPENDENT)
    // TODO checkDuplicationOfStoredKeys: DEPENDENT checkDuplicationOfStoredKeys()
    // TODO buildInternal: DEPENDENT buildInternal(T, V &, V *, T *, DEPENDENT *, DEPENDENT)
    static const T s_invalidIdx;
    // TODO m_numLeaves: its type differs between instantiations, such as int
    // TODO m_numObjects: its type differs between instantiations, such as int
    // TODO m_numObjPerLeaf: its type differs between instantiations, such as int
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager m_nodeManager;
    T m_rootNodeIdx;
    hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<T, hkContainerHeapAllocator> m_freeLeafDataIdx;
};
