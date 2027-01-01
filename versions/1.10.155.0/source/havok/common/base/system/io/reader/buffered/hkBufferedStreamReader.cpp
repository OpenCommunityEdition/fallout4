#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

int refillBuffer(hkStreamReader *, void *, int);

hkBufferedStreamReader::~hkBufferedStreamReader() {
    m_stream->removeReference();
}

int hkBufferedStreamReader::skip(int nbytes) {
    int buffered = m_buf.size - m_buf.current;
    int skipped = 0;
    if (nbytes > buffered) {
        m_buf.current = 0;
        m_buf.size = 0;
        nbytes -= buffered;
        int toSkip = nbytes / 512;
        int n = m_stream->skip(toSkip);
        if (n < toSkip)
            return n + buffered;
        nbytes -= toSkip;
        skipped = toSkip + buffered;
        buffered = refillBuffer(m_stream, m_buf.begin, m_buf.capacity);
        m_buf.size = buffered;
    }
    int iValue = nbytes < buffered ? nbytes : buffered;
    m_buf.current += iValue;
    return iValue + skipped;
}

int hkBufferedStreamReader::peek(void *buf, int nbytes) {
    if (nbytes > m_buf.capacity - 512)
        return -1;
    if (m_buf.current + nbytes > m_buf.size) {
        int nleft = m_buf.size - m_buf.current;
        int newStart = 512 - nleft % 512;
        if (newStart != m_buf.current && nleft)
            hkMemUtil::memMove(&m_buf.begin[newStart], &m_buf.begin[m_buf.current], nleft);
        m_buf.current = newStart;
        m_buf.size = newStart + nleft;
        m_buf.size += refillBuffer(m_stream, &m_buf.begin[m_buf.size], m_buf.capacity - m_buf.size);
    }
    int n = m_buf.size - m_buf.current;
    if (nbytes < n)
        n = nbytes;
    hkMemUtil::memCpy(buf, &m_buf.begin[m_buf.current], n);
    return n;
}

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
