#include <stdio.h>
#include <windows.h>
#include "havok/common/base/system/io/platform/stdio/hkstdiostreamreader.h"
#include "havok/common/base/types/hkbasetypes.h"

hkStdioStreamReader::~hkStdioStreamReader() {
    if (m_handle)
        fclose(static_cast<_iobuf *>(m_handle));
}

hkBool hkStdioStreamReader::isOk() const {
    return m_isOk;
}

int hkStdioStreamReader::tell() const {
    return ftell(static_cast<_iobuf *>(m_handle));
}
