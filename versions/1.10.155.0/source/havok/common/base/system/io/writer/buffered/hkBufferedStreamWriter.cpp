#include "havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

void hkBufferedStreamWriter::flush() {
    flushBuffer();
    if (m_stream)
        m_stream->flush();
}

hkBool hkBufferedStreamWriter::isOk() const {
    return m_stream ? m_stream->isOk() : hkBool(m_bufSize != m_bufCapacity);
}

hkBool hkBufferedStreamWriter::seekTellSupported() const {
    return m_stream ? m_stream->seekTellSupported() : hkBool(true);
}

hkBool hkBufferedStreamWriter::isBuffered() const {
    return hkBool(true);
}
