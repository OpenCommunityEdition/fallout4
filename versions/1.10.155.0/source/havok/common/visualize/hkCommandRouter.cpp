#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkcommandrouter.local.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkBool hkReplayStreamReader::isOk() const {
    return m_stream->isOk();
}

void hkReplayStreamReader::rewind() {
    m_current = 0;
}
