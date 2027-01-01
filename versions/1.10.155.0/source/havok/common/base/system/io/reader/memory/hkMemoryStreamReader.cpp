#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"

hkBool hkMemoryStreamReader::isOk() const {
    return hkBool(!m_hitEof);
}

int hkMemoryStreamReader::peek(void *destination, int requested) {
    int position = m_bufCurrent;
    int count = requested;
    int remaining = m_bufSize - position;
    if (remaining < count)
        count = remaining;
    hkMemUtil::memCpy(destination, &m_buf[position], count);
    return count;
}

int hkMemoryStreamReader::tell() const {
    return m_bufCurrent;
}
