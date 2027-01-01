#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/system/io/writer/offsetonly/hkoffsetonlystreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter() : m_offset(0), m_eofOffset(0) {}

hkBool hkOffsetOnlyStreamWriter::isOk() const {
    return hkBool(true);
}

int hkOffsetOnlyStreamWriter::write(const void *apBuffer, int aiValue) {
    m_offset += aiValue;
    m_eofOffset = m_offset > m_eofOffset ? m_offset : m_eofOffset;
    return aiValue;
}

hkBool hkOffsetOnlyStreamWriter::seekTellSupported() const {
    return hkBool(true);
}

hkResult hkOffsetOnlyStreamWriter::seek(int aiValue, hkStreamWriter::SeekWhence aeSeekWhence) {
    switch (aeSeekWhence) {
    case hkStreamWriter::STREAM_END:
        m_offset = m_eofOffset - aiValue;
        break;
    case hkStreamWriter::STREAM_CUR:
        m_offset += aiValue;
        break;
    case hkStreamWriter::STREAM_SET:
        m_offset = aiValue;
        break;
    }
    m_eofOffset = m_offset > m_eofOffset ? m_offset : m_eofOffset;
    return hkResult(HK_SUCCESS);
}

int hkOffsetOnlyStreamWriter::tell() const {
    return m_offset;
}
