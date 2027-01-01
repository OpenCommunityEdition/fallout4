#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

extern const hkClass hkBufferedStreamWriterClass;

const hkClass hkBufferedStreamWriterClass("hkBufferedStreamWriter", 0, sizeof(hkBufferedStreamWriter), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter *s, int bufSize) : m_stream(s), m_ownBuffer(true) {
    if (m_stream)
        m_stream->addReference();
    m_buf = static_cast<char *>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), bufSize * 1, 64));
    m_bufSize = 0;
    m_bufCapacity = bufSize;
}

hkBufferedStreamWriter::hkBufferedStreamWriter(void *mem, int memSize, hkBool memoryIsString) : m_stream(0),
    m_buf(static_cast<char *>(mem)), m_bufSize(0), m_bufCapacity(memoryIsString ? memSize - 1 : memSize), m_ownBuffer('\0') {
    if (memoryIsString)
        hkString::memSet(mem, 0, memSize);
}

int hkBufferedStreamWriter::flushBuffer() {
    if (m_stream) {
        int iSize = m_bufSize;
        int iTotal = 0;
        while (iTotal < iSize) {
            int iWritten = m_stream->write(&m_buf[iTotal], iSize - iTotal);
            iTotal += iWritten;
            if (!iWritten)
                return iTotal;
        }
        m_bufSize = 0;
        return iTotal;
    }
    return 0;
}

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

int hkBufferedStreamWriter::tell() const {
    int delta;
    if (m_stream) {
        delta = m_stream->tell();
        if (delta < 0)
            return -1;
    } else {
        delta = 0;
    }
    return m_bufSize + delta;
}

hkBool hkBufferedStreamWriter::isBuffered() const {
    return hkBool(true);
}
