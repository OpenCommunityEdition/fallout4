#pragma once
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hknpCollisionFilter;
class hknpSimulationThreadContext;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hknpBodyIdPair;
template <class KEY, class VALUE, class AABB> class hknpHybridAabbTree;

template <class KEY, class VALUE, class AABB>
class hknpHybridAabbTree {
public:
    struct Node {
        struct NodeDataType {
            KEY m_childIdx[2];
        };
        struct NodeLeafType {
            KEY m_leafArrayIdx;
            KEY m_leafFlg;
        };
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        bool isLeaf() const { return m_leafData.m_leafFlg == s_leafFlag; }
        void setLeafData(KEY idx) {
            m_leafData.m_leafFlg = s_leafFlag;
            m_leafData.m_leafArrayIdx = idx;
        }
        void setChild(int i, KEY childIdx) { m_nodeData.m_childIdx[i] = childIdx; }
        KEY getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
        AABB m_volume;
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct LeafData {
        AABB &expandOne() {
            m_numAabbs++;
            return m_aabbs[m_numAabbs - 1];
        }
        void clear() {
            m_numAabbs = 0;
            m_age = 0;
        }
        void invalidate(int i) {
            m_aabbs[i].setEndMarker();
            m_numAabbs--;
        }
        void removeAtAndCopy(int index);
        void addFooter();
        void calcLeafAabb(AABB &aabbOut) const;
        void quickSortAabbs();
        void incrementAge() { m_age++; }
        int m_numAabbs;
        KEY m_age;
        AABB m_aabbs[31];
    };
    struct PtrPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PtrPair);
        PtrPair(void *a, void *b) : m_a(a), m_b(b) {}
        PtrPair() {}
        void *m_a;
        void *m_b;
    };
    struct KeyPair {
        KeyPair(KEY a, KEY b) : m_a(a), m_b(b) {}
        KeyPair() {}
        bool operator==(const KeyPair &in) const { return m_a == in.m_a && m_b == in.m_b; }
        KEY m_a;
        KEY m_b;
    };
    class NodeManager {
    public:
        NodeManager() {}
        KEY pushBack(Node &node);
        Node *newNode(KEY &newNodeIdx);
        void deleteNode(KEY idx) { removeAt(idx); }
        const Node *getNode(KEY idx) const;
        Node *getNode(KEY idx);
        void removeAt(KEY nodeIdx);
        void reserve(KEY size);
        void reserveFreeListBy(KEY incSize);
        void clear();
        int getNodeBufferSize() const { return m_nodes.getSize(); }
    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<KEY, hkContainerHeapAllocator> m_freeList;
    };
    typedef AABB AabbT;
    enum {
        s_leafFlag = 0x7FFFFFFF,
    };
    Node *getChild(const Node *node, int i) const { return getNode(node->getChildIdx(i)); }
    Node *getNode(KEY nodeIdx) const { return const_cast<Node *>(m_nodeManager.getNode(nodeIdx)); }
    Node *getRootNode() const { return m_rootNodeIdx == s_leafFlag ? 0 : getNode(m_rootNodeIdx); }
    Node *getRootNodeNonZero() const { return getNode(m_rootNodeIdx); }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHybridAabbTree);
    hknpHybridAabbTree(int numObjPerLeaf);
    ~hknpHybridAabbTree();
    void build(AABB *volumes, KEY *userDatas, int numObjects);
    void clear();
    int fixupVolume(Node *node);
    KEY allocateLeafDataIdx();
    void deallocateLeafDataIdx(KEY idx);
    int getNumObjPerLeaf() const { return m_numObjPerLeaf; }
    static void queryAabb(const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, KEY rootNodeIdx, const AABB &queryVolume, hkArray<KEY, hkContainerHeapAllocator> &leafIdxOut);
    static void queryTreeCollision(const hknpSimulationThreadContext &context, const hknpCollisionFilter *collisionFilter, const hknpHybridAabbTree<KEY, VALUE, AABB> *treeA, const hknpHybridAabbTree<KEY, VALUE, AABB> *treeB, hkBlockStream<hknpBodyIdPair>::Writer *pairWriter, const AABB *previousAabbs);
    static void queryTreeCollision(const hknpHybridAabbTree<KEY, VALUE, AABB> *treeA, const hknpHybridAabbTree<KEY, VALUE, AABB> *treeB, hkArray<PtrPair, hkContainerHeapAllocator> *leafPairsOut);
    static int queryAabbBatch(const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, const Node *root, const AABB *aabbs, const KEY *userDatas, int numAabbs, KeyPair *hitArray, int hitCapacity);
    static int queryLeafWithVolumeBatch(const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, const LeafData *leafData, const AABB *volumeStart, const KEY *userDataStart, const int *idxArray, int numIdx, KeyPair *hitArray, int hitCapacity);
    static int leafLeafCollision(const LeafData &leafDataA, const LeafData &leafDataB, const Node *nodeA, const Node *nodeB, KeyPair *currentPair, int capacity);
    static KEY queryClosestLeaf(const Node *root, const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, KEY *point, KEY initialDistance2);
    static void collectNodes(KEY rootIdx, const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, hkArray<KEY, hkContainerHeapAllocator> *internals, hkArray<KEY, hkContainerHeapAllocator> *leaves);
    static void collectNodes(const Node *rootIdx, const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, hkArray<const Node *, hkContainerHeapAllocator> *internals, hkArray<const Node *, hkContainerHeapAllocator> *leaves);
    static void collectLeaves(KEY rootIdx, const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, hkArray<KEY, hkContainerHeapAllocator> &leafIdxOut);
    static void collectLeaves(const Node *rootIdx, const hknpHybridAabbTree<KEY, VALUE, AABB> *tree, hkArray<const Node *, hkContainerHeapAllocator> &leafIdxOut);
    static void quickSortAabbs(AABB *aabbs, int size);
    void checkDuplicationOfStoredKeys();
private:
    int buildInternal(KEY rootIdx, AABB &rootSpace, AABB *volumes, KEY *userDatas, int *idxArray, int numObjects);
public:
    static const KEY s_invalidIdx;
    NodeManager m_nodeManager;
    KEY m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<KEY, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.inl"
