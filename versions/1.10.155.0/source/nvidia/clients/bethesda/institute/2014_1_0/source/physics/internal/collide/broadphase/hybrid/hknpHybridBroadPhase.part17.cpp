#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141793990
// hknpHybridBroadPhaseUtils::buildLeaf   hknphybridbroadphaseutils.cxx:1852
namespace f4m_1417939a0 {
// Quantized 16-bit axis-aligned bounding box.
struct __declspec(align(16)) hkAabb16
{
    union
    {
        struct
        {
            hkUint16 m_min[3];
            hkUint16 m_key;
            hkUint16 m_max[3];
            hkUint16 m_key1;
        };
        // Q14: 16-byte vector member makes struct assignment emit aligned SSE movaps/movdqa.
        __m128i m_quad;
    };

    __forceinline void setKey(hkUint32 key)
    {
        m_key = static_cast<hkUint16>(key & 0xffff);
        m_key1 = static_cast<hkUint16>(key >> 16);
    }

    void setExtents(const hkAabb16* aabbsIn, int numAabbsIn);
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline bool operator()(const T& a, const T& b) const { return a.m_min[0] < b.m_min[0]; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int iSize)
    {
        quickSort(pArr, iSize, less<T>());
    }
}

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const void* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    unsigned short m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    unsigned int m_motionToBodyRotation;
    unsigned __int64 m_userData;
};

template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        AabbType m_volume;
        unsigned int m_leafArrayIdx;
        unsigned int m_leafFlg;
        int m_totalNumberOfLeafs;

        __forceinline void setLeafData(unsigned int idx)
        {
            m_leafArrayIdx = idx;
            m_leafFlg = INVALID_IDX;
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        AabbType m_aabbs[31];

        __forceinline void clear()
        {
            m_numAabbs = 0;
            m_age = 0;
        }

        __forceinline void addFooter()
        {
            AabbType* f0 = &m_aabbs[m_numAabbs];
            f0->m_min[0] = 0xFFFF;
            f0->m_min[1] = 0x7FFF;
            f0->m_min[2] = 0x7FFF;
            f0->m_max[1] = 0;
            f0->m_max[2] = 0;
            f0->m_max[0] = 0;

            AabbType* f1 = &m_aabbs[m_numAabbs + 1];
            f1->m_min[0] = 0xFFFF;
            f1->m_min[1] = 0x7FFF;
            f1->m_min[2] = 0x7FFF;
            f1->m_max[1] = 0;
            f1->m_max[2] = 0;
            f1->m_max[0] = 0;
        }
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    __forceinline Node* getNode(unsigned int idx)
    {
        return &m_nodeManager.m_nodes[static_cast<int>(idx)];
    }

    __forceinline unsigned int allocateLeafDataIdx()
    {
        m_numLeaves++;
        if (m_freeLeafDataIdx.getSize() != 0)
        {
            unsigned int idx = m_freeLeafDataIdx.back();
            m_freeLeafDataIdx.popBack();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
        else
        {
            unsigned int idx = static_cast<unsigned int>(m_leafDatas.getSize());
            m_leafDatas.expandOne();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
    }

    static __forceinline void calcLeafAabb(Node* node, const LeafData* leafData)
    {
        node->m_volume.setExtents(leafData->m_aabbs, leafData->m_numAabbs);
    }

    static __forceinline void quickSortAabbs(AabbType* aabbs, int numAabbs)
    {
        hkAlgorithm::quickSort(aabbs, numAabbs);
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

class hknpHybridBroadPhaseUtils
{
public:
    static __forceinline void setTreeLeafIdx(hknpBody& body, unsigned int nodeIdx)
    {
        body.m_broadPhaseId = (body.m_broadPhaseId & 0xE0000000) | nodeIdx;
    }

    static void buildLeaf(
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int nodeIdx,
        hknpBody* bodies,
        hknpBodyId* ids,
        int numObjects);
};

// Populates a hybrid AABB tree leaf node from a batch of physics bodies, computes its bounds,
// writes the two sentinel footers, and sorts the leaf's AABBs along the X axis.
// src: PC_PDB_2019 0x1417939a0
void hknpHybridBroadPhaseUtils::buildLeaf(
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int nodeIdx,
    hknpBody* bodies,
    hknpBodyId* ids,
    int numObjects)
{
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    Tree::Node* node = tree->getNode(nodeIdx);
    unsigned int thisLeafIdx = tree->allocateLeafDataIdx();
    node->setLeafData(thisLeafIdx);

    // Q14: __restrict (HK_RESTRICT) allows the body AABB load to interleave with the broadPhaseId update.
    Tree::LeafData* __restrict leafData = &tree->m_leafDatas[static_cast<int>(thisLeafIdx)];
    leafData->m_numAabbs = numObjects;
    for (int i = 0; i < leafData->m_numAabbs; i++)
    {
        hknpBodyId idx = ids[i];
        hknpBody& body = bodies[idx.value()];
        leafData->m_aabbs[i] = body.m_aabb;
        leafData->m_aabbs[i].setKey(idx.value());
        setTreeLeafIdx(body, nodeIdx);
    }

    Tree::calcLeafAabb(node, leafData);
    leafData->addFooter();
    Tree::quickSortAabbs(leafData->m_aabbs, leafData->m_numAabbs);
}
}   // namespace f4m_1417939a0

// @f4 0x141794980
// hknpHybridBroadPhaseUtils::removeFromLeaf   hknphybridbroadphaseutils.cxx:712
namespace f4m_141794990 {
struct __declspec(align(16)) hkAabb16 {
  hkUint16 m_min[3], m_key, m_max[3], m_key1;
  unsigned getKey() const { return (m_key1 << 16) | m_key; }
  void setEmpty() {
    m_min[0] = m_min[1] = m_min[2] = 0xffff;
    m_max[0] = m_max[1] = m_max[2] = 0;
    m_key = m_key1 = 0;
  }
  void setSentinel() {
    m_min[0] = 0xffff;
    m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
  }
  unsigned containsDontTouch(const hkAabb16 &b) const {
    int x0 = m_max[0] - b.m_max[0] - 1;
    int y0 = m_max[1] - b.m_max[1] - 1;
    int z0 = m_max[2] - b.m_max[2] - 1;
    int x1 = b.m_min[0] - m_min[0] - 1;
    int y1 = b.m_min[1] - m_min[1] - 1;
    int z1 = b.m_min[2] - m_min[2] - 1;
    return ~((x0 | y0 | z0) | (x1 | y1 | z1)) & 0x8000;
  }
  void copyBounds(const hkAabb16 &bounds) {
    *reinterpret_cast<hkIntVector *>(this) =
        reinterpret_cast<const hkIntVector &>(bounds);
  }
  void set(const hkAabb16 &b) {
    hkVector4f v;
    v.load<4>(reinterpret_cast<const float *>(&b));
    v.store<4>(reinterpret_cast<float *>(this));
  }
  void includeAabb(const hkAabb16 &b) {
    m_max[0] = hkMath::max2(m_max[0], b.m_max[0]);
    m_max[1] = hkMath::max2(m_max[1], b.m_max[1]);
    m_max[2] = hkMath::max2(m_max[2], b.m_max[2]);
    m_min[0] = hkMath::min2(m_min[0], b.m_min[0]);
    m_min[1] = hkMath::min2(m_min[1], b.m_min[1]);
    m_min[2] = hkMath::min2(m_min[2], b.m_min[2]);
  }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
    void removeAtAndCopy(int location) {
      --m_numAabbs;
      for (int i = location; i < m_numAabbs; ++i)
        m_aabbs[i].copyBounds(m_aabbs[i + 1]);
      m_aabbs[m_numAabbs].setSentinel();
    }
  };
  struct NodeManager {
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeNodes;
  } m_nodeManager;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
struct hknpBodyId {
  unsigned m_value;
};
class hknpBody;
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *,
                             hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *,
                             unsigned);
};
// src: PC_PDB_2019 0x141794990
void hknpHybridBroadPhaseUtils::removeFromLeaf(
    hknpBodyId *idx, int numIdx, hknpBody *bodies,
    hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree,
    unsigned leafNodeIdx) {
  Tree::Node &thisLeaf =
      tree->m_nodeManager.m_nodes[static_cast<int>(leafNodeIdx)];
  Tree::LeafData &thisLeafData = tree->m_leafDatas[thisLeaf.m_leafData];
  int newLeafSize = thisLeafData.m_numAabbs - numIdx;
  tree->m_numObjects -= numIdx;
  if (!newLeafSize) {
    thisLeafData.m_numAabbs = 0;
    thisLeaf.m_volume.setEmpty();
    return;
  }
  for (int iIdx = 0; iIdx < numIdx; ++iIdx) {
    hknpBodyId bid = idx[iIdx];
    int location = -1;
    for (int j = 0; j < thisLeafData.m_numAabbs; ++j) {
      if (thisLeafData.m_aabbs[j].getKey() == bid.m_value) {
        location = j;
        break;
      }
    }
    unsigned contained =
        thisLeaf.m_volume.containsDontTouch(thisLeafData.m_aabbs[location]);
    thisLeafData.removeAtAndCopy(location);
    if (!contained) {
      hkAabb16 vol;
      vol.set(thisLeafData.m_aabbs[0]);
      for (int j = 1; j < thisLeafData.m_numAabbs; ++j)
        vol.includeAabb(thisLeafData.m_aabbs[j]);
      thisLeaf.m_volume.copyBounds(vol);
    }
  }
}
}   // namespace f4m_141794990
