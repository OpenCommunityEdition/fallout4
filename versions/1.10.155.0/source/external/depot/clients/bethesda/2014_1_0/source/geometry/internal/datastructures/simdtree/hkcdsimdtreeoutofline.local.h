#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

class hkIntVector;
namespace hkcdSimdTreeUtils { struct BufferedQuery; }

namespace hkcdSimdTreeUtils {

struct LeafCollectorQuery {
    LeafCollectorQuery();
    void processSimdTreeLeaf(unsigned int leaf);
    void processSimdTreeLeaves(const hkIntVector & leaves, int numLeaves);
    void flush(bool force);
    unsigned int m_leaves[64];  // 0x0
    int m_numLeaves;  // 0x100
    hkcdSimdTree::LeafCollector * m_collector;  // 0x108
};

struct BufferedQuery {
    enum Config {
        MARGIN = 64,
        CAPACITY = 256,
        THRESHOLD = 192,
    };
    BufferedQuery(hkcdSimdTree::PairCollector * collector);
    ~BufferedQuery();
    void flushIfNeeded();
    void flush();
    void processSimdTreeLeaves(const hkIntVector & va, const hkIntVector & vb, int count);
    void processSimdTreeLeaves(unsigned int va, const hkIntVector & vb, int count);
    unsigned int m_lanes[2][256];  // 0x0
    hkcdSimdTree::PairCollector * m_collector;  // 0x800
    int m_size;  // 0x808
};

template <int T, class U>
struct PairwiseQueryWrapper {
    PairwiseQueryWrapper(unsigned int operand, hkcdSimdTreeUtils::BufferedQuery & query);
    void processSimdTreeLeaves(const hkIntVector & leaves, int count);
    void flushIfNeeded();
    hkIntVector m_operand;
    hkcdSimdTreeUtils::BufferedQuery & m_query;
};

}  // namespace hkcdSimdTreeUtils
