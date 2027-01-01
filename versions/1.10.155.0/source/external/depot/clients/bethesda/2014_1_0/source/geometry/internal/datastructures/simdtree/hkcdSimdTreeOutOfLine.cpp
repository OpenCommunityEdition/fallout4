#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtreeoutofline.local.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

namespace hkcdSimdTreeUtils {

LeafCollectorQuery::LeafCollectorQuery() : m_numLeaves(0) {}

BufferedQuery::BufferedQuery(hkcdSimdTree::PairCollector *collector) : m_collector(collector), m_size(0) {
    m_lanes[0][255] = 0xCF213844;
    m_lanes[1][255] = 0xCF213844;
}

}  // namespace hkcdSimdTreeUtils
