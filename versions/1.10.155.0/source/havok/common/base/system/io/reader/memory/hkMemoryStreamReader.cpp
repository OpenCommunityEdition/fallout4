#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"

hkBool hkMemoryStreamReader::isOk() const {
    return hkBool(!m_hitEof);
}

int hkMemoryStreamReader::tell() const {
    return m_bufCurrent;
}
