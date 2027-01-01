#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtreeoutofline.local.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

namespace hkcdSimdTreeUtils {

LeafCollectorQuery::LeafCollectorQuery() : m_numLeaves(0) {}

void BufferedQuery::flushIfNeeded() {
    if (m_size >= 192) {
        m_collector->addPairs(&m_lanes[0][0], &m_lanes[1][0], m_size);
        m_size = 0;
    }
}

void BufferedQuery::flush() {
    if (m_size > 0) {
        m_collector->addPairs(&m_lanes[0][0], &m_lanes[1][0], m_size);
        m_size = 0;
    }
}

}  // namespace hkcdSimdTreeUtils
