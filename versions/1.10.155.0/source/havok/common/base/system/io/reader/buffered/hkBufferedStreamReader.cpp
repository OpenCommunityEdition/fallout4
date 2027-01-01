#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkSeekableStreamReader *hkBufferedStreamReader::isSeekTellSupported() {
    return m_seekStream ? this : 0;
}

hkResult hkBufferedStreamReader::seek(int aiValue, hkSeekableStreamReader::SeekWhence aeSeekWhence) {
    m_buf.current = 0;
    m_buf.size = 0;
    return m_seekStream->seek(aiValue, aeSeekWhence);
}

int hkBufferedStreamReader::tell() const {
    int iTell = m_seekStream->tell();
    if (iTell >= 0)
        return m_buf.current - m_buf.size + iTell;
    return -1;
}
