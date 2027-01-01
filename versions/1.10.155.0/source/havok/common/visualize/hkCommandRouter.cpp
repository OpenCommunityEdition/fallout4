#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkcommandrouter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

int hkReplayStreamReader::read(void *buf, int nbytes) {
    int size = m_buf.getSize();
    unsigned int needed = m_current + nbytes - size;
    if (static_cast<int>(needed) > 0) {
        char *dst = m_buf.expandBy(needed);
        int nread = m_stream->read(dst, needed);
        nbytes = nread - m_current + size;
        m_buf.setSize(m_current + nbytes);
    }
    hkString::memCpy(buf, &m_buf.begin()[m_current], nbytes);
    m_current += nbytes;
    return nbytes;
}

hkBool hkReplayStreamReader::isOk() const {
    return m_stream->isOk();
}

void hkReplayStreamReader::rewind() {
    m_current = 0;
}
