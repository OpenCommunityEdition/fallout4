#include <intrin.h>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtreeoutofline.local.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "shared/tesforms/gameplay/genericstack.h"

namespace hkcdSimdTreeUtils {

LeafCollectorQuery::LeafCollectorQuery() : m_numLeaves(0) {}

}  // namespace hkcdSimdTreeUtils

hkcdSimdTreeUtils::BufferedQuery::~BufferedQuery() {
    if (m_lanes[0][255] != 3475060804) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Stack overflow";
        if (hkError::messageError(-901813233, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 83))
            __debugbreak();
    }
    if (m_lanes[1][255] != 3475060804) {
        char aBuffer[512];
        hkErrStream kErrStream(aBuffer, 512);
        kErrStream << "Stack overflow";
        if (hkError::messageError(-901813233, aBuffer, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 84))
            __debugbreak();
    }
    if (m_size > 0) {
        m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
        m_size = 0;
    }
}

namespace hkcdSimdTreeUtils {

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
