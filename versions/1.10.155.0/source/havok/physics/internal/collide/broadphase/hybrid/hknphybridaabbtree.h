#pragma once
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
        bool isLeaf() const;
        void setLeafData(KEY idx);
        void setChild(int i, KEY childIdx);
        KEY getChildIdx(int i) const;
        AABB m_volume;
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct LeafData {
        AABB &expandOne();
        void clear();
        void invalidate(int i);
        void removeAtAndCopy(int index);
        void addFooter();
        void calcLeafAabb(AABB &aabbOut) const;
        void quickSortAabbs();
        void incrementAge();
        int m_numAabbs;
        KEY m_age;
        AABB m_aabbs[31];
    };
    struct PtrPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PtrPair);
        PtrPair(void *a, void *b);
        PtrPair();
        void *m_a;
        void *m_b;
    };
    struct KeyPair {
        KeyPair(KEY a, KEY b);
        KeyPair();
        bool operator==(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair &in) const;
        KEY m_a;
        KEY m_b;
    };
    class NodeManager {
    public:
        NodeManager();
        KEY pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node &node);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *newNode(KEY &newNodeIdx);
        void deleteNode(KEY idx);
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY idx) const;
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY idx);
        void removeAt(KEY nodeIdx);
        void reserve(KEY size);
        void reserveFreeListBy(KEY incSize);
        void clear();
        int getNodeBufferSize() const;
    private:
        hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator> m_nodes;
        hkArray<KEY, hkContainerHeapAllocator> m_freeList;
    };
    typedef AABB AabbT;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getChild(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *node, int i) const;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getNode(KEY nodeIdx) const;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getRootNode() const;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *getRootNodeNonZero() const;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHybridAabbTree);
    hknpHybridAabbTree(int numObjPerLeaf);
    ~hknpHybridAabbTree();
    void build(AABB *volumes, KEY *userDatas, int numObjects);
    void clear();
    int fixupVolume(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *node);
    KEY allocateLeafDataIdx();
    void deallocateLeafDataIdx(KEY idx);
    int getNumObjPerLeaf() const;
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
