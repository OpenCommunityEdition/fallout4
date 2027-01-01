#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

namespace hkString { int strLen(const char *); }

hkParserBuffer::hkParserBuffer(hkStreamReader *reader) : m_reader(reader) {
    m_reader->addReference();
    m_buffer.setSize(1);
    *m_buffer.begin() = '\0';
    m_buffer.setSizeUnchecked(0);
    m_pos = const_cast<char *>(m_buffer.begin());
    m_bufferStart = 0;
    m_lexemeStart = 0;
    m_row = 0;
    m_col = 0;
}

void hkParserBuffer::lexemeCommit() {
    char *end = m_pos;
    for (char *current = &m_buffer[m_lexemeStart]; current < end; ++current) {
        unsigned char c = *current;
        if (c == 13 || c == 10) {
            ++m_row;
            m_col = 0;
        }
    }
    m_lexemeStart = m_pos - m_buffer.begin();
}

hkBool hkParserBuffer::match(const char *apString) {
    return match(apString, hkString::strLen(apString));
}
