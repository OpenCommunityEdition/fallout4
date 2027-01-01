#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x14179c560
// TraverseHelper<unsigned int,unsigned int,hkAabb16>::fillAndReturn   hknphybridbroadphaseutils.cxx:396
namespace f4m_14179c570 {
// Havok's quantized bounding box.  src: PC_PDB_2019 (class name)
struct hkAabb16 {
    uint16_t m_min[3];  // src: reasoned name
    uint16_t m_key;     // src: reasoned name
    uint16_t m_max[3];  // src: reasoned name
    uint16_t m_key1;    // src: reasoned name
};

// The allocator of temporary Havok containers.  src: PC_PDB_2019 (class name)
struct hkContainerTempAllocator;

// Havok's dynamic array: data pointer, element count, capacity and flags.  src: PC_PDB_2019 (class name)
template <class T>
class hkArrayBase {
public:
    T* m_data;                 // src: reasoned name
    int m_size;                // src: reasoned name
    int m_capacityAndFlags;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

// A Havok array with room for N elements inside the object.  src: PC_PDB_2019 (class name)
template <class T, int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];  // src: reasoned name
};

// The bounding-volume tree of the hybrid broad phase.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree {
public:
    // One tree node: its box and the indices of its two children (the second is 0x7fffffff on a leaf).
    // src: PC_PDB_2019 (class name)
    struct Node {
        AabbType m_aabb;        // src: reasoned name
        int m_children[2];      // src: reasoned name
        uint64_t unk18;
    };

    hkArray<Node, hkContainerTempAllocator> m_nodes;  // src: reasoned name
};

// Flattens a tree into a list of levels and the leaves in visiting order.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class TraverseHelper {
public:
    typedef hknpHybridAabbTree<KeyType, ValueType, AabbType> Tree;
    typedef typename Tree::Node Node;

    // One visited node: its first leaf, the leaf counts and level indices of its two subtrees.
    // src: PC_PDB_2019 (class name)
    struct LevelData {
        int m_firstLeaf;     // src: reasoned name
        int m_leftCount;     // src: reasoned name
        int m_rightCount;    // src: reasoned name
        int m_leftLevel;     // src: reasoned name
        int m_rightLevel;    // src: reasoned name
    };

    int fillAndReturn(Node* node, int& levelIndex, int leafIndex);

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_levels;    // src: reasoned name
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves; // src: reasoned name
    Tree* m_tree;                                                          // src: reasoned name
};

// Records the node at the next level and its leaves from leafIndex on; returns the index after its last leaf.
// src: PC_PDB_2019 0x14179c570
template <class KeyType, class ValueType, class AabbType>
int TraverseHelper<KeyType, ValueType, AabbType>::fillAndReturn(Node* node, int& levelIndex, int leafIndex)
{
    LevelData& level = m_levels.m_data[levelIndex];
    if (node->m_children[1] == 0x7fffffff) {
        level.m_firstLeaf = leafIndex;
        level.m_leftCount = 0;
        level.m_rightCount = 0;
        ++levelIndex;
        m_leaves.m_data[leafIndex] = node;
        return leafIndex + 1;
    }
    level.m_firstLeaf = leafIndex;
    ++levelIndex;
    level.m_leftLevel = levelIndex;
    int middle = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[0]], levelIndex, leafIndex);
    level.m_leftCount = middle - leafIndex;
    level.m_rightLevel = levelIndex;
    int end = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[1]], levelIndex, middle);
    level.m_rightCount = end - middle;
    return end;
}

template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::fillAndReturn(Node* node, int& levelIndex, int leafIndex);
}   // namespace f4m_14179c570

// @f4 0x14179c6a0
// `anonymous namespace'::DirtyBodyDispatcher<256>::flush   hknphybridbroadphase.cpp:224
namespace f4m_14179c6b0 {
struct FunctionState_14179c6b0
{
    void* unk00;                    
    uint64_t unk08;                 
    void* unk10;                    
    uint32_t unk18;                 
    uint8_t unk1c[0x404];           
    void* unk420;                   
};

void hknpHybridBroadPhaseInternals_assignBodiesToTrees(void* arg1, void* arg2, void* arg3, uint32_t arg4, uint64_t arg5);

void DirtyBodyDispatcher_flush(FunctionState_14179c6b0* function)
{
    uint64_t arg5 = function->unk08;
    uint32_t arg4 = function->unk18;
    void* arg2 = function->unk10;
    void* arg3 = &function->unk420;
    void* arg1 = function->unk00;
    hknpHybridBroadPhaseInternals_assignBodiesToTrees(arg1, arg2, arg3, arg4, arg5);
    function->unk18 = 0;
}
}   // namespace f4m_14179c6b0
