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
        bool operator==(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair &in) const { return m_a == in.m_a && m_b == in.m_b; }
        KEY m_a;
        KEY m_b;
    };
    class NodeManager {
    public:
        NodeManager() {}
        KEY pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node &node);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *newNode(KEY &newNodeIdx);
        void deleteNode(KEY idx) { removeAt(idx); }
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY idx) const;
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY idx);
        void removeAt(KEY nodeIdx);
        void reserve(KEY size);
        void reserveFreeListBy(KEY incSize);
        void clear();
        int getNodeBufferSize() const { return m_nodes.getSize(); }
    private:
        hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator> m_nodes;
        hkArray<KEY, hkContainerHeapAllocator> m_freeList;
    };
    typedef AABB AabbT;
    enum {
        s_leafFlag = 0x7FFFFFFF,
    };
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getChild(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *node, int i) const { return getNode(node->getChildIdx(i)); }
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY nodeIdx) const { return const_cast<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *>(m_nodeManager.getNode(nodeIdx)); }
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getRootNode() const { return m_rootNodeIdx == s_leafFlag ? 0 : getNode(m_rootNodeIdx); }
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getRootNodeNonZero() const { return getNode(m_rootNodeIdx); }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHybridAabbTree);
    hknpHybridAabbTree(int numObjPerLeaf);
    ~hknpHybridAabbTree();
    void build(AABB *volumes, KEY *userDatas, int numObjects);
    void clear();
    int fixupVolume(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *node);
    KEY allocateLeafDataIdx();
    void deallocateLeafDataIdx(KEY idx);
    int getNumObjPerLeaf() const { return m_numObjPerLeaf; }
    static void queryAabb(const hknpHybridAabbTree<KEY, KEY, AABB> *tree, KEY rootNodeIdx, const AABB &queryVolume, hkArray<KEY, hkContainerHeapAllocator> &leafIdxOut);
    static void queryTreeCollision(const hknpSimulationThreadContext &context, const hknpCollisionFilter *collisionFilter, const hknpHybridAabbTree<KEY, KEY, AABB> *treeA, const hknpHybridAabbTree<KEY, KEY, AABB> *treeB, hkBlockStream<hknpBodyIdPair>::Writer *pairWriter, const AABB *previousAabbs);
    static void queryTreeCollision(const hknpHybridAabbTree<KEY, KEY, AABB> *treeA, const hknpHybridAabbTree<KEY, KEY, AABB> *treeB, hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator> *leafPairsOut);
    static int queryAabbBatch(const hknpHybridAabbTree<KEY, KEY, AABB> *tree, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *root, const AABB *aabbs, const KEY *userDatas, int numAabbs, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *hitArray, int hitCapacity);
    static int queryLeafWithVolumeBatch(const hknpHybridAabbTree<KEY, KEY, AABB> *tree, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData *leafData, const AABB *volumeStart, const KEY *userDataStart, const int *idxArray, int numIdx, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *hitArray, int hitCapacity);
    static int leafLeafCollision(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &leafDataA, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &leafDataB, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *nodeA, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *nodeB, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair *currentPair, int capacity);
    static KEY queryClosestLeaf(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *root, const hknpHybridAabbTree<KEY, KEY, AABB> *tree, KEY *point, KEY initialDistance2);
    static void collectNodes(KEY rootIdx, const hknpHybridAabbTree<KEY, KEY, AABB> *tree, hkArray<KEY, hkContainerHeapAllocator> *internals, hkArray<KEY, hkContainerHeapAllocator> *leaves);
    static void collectNodes(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *rootIdx, const hknpHybridAabbTree<KEY, KEY, AABB> *tree, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> *internals, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> *leaves);
    static void collectLeaves(KEY rootIdx, const hknpHybridAabbTree<KEY, KEY, AABB> *tree, hkArray<KEY, hkContainerHeapAllocator> &leafIdxOut);
    static void collectLeaves(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *rootIdx, const hknpHybridAabbTree<KEY, KEY, AABB> *tree, hkArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, hkContainerHeapAllocator> &leafIdxOut);
    static void quickSortAabbs(AABB *aabbs, int size);
    void checkDuplicationOfStoredKeys();
private:
    int buildInternal(KEY rootIdx, AABB &rootSpace, AABB *volumes, KEY *userDatas, int *idxArray, int numObjects);
public:
    static const KEY s_invalidIdx;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager m_nodeManager;
    KEY m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<KEY, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.inl"
