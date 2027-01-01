#include <stdio.h>
#include <windows.h>
#include "havok/common/base/system/io/platform/stdio/hkstdiostreamreader.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkStdioStreamReader::~hkStdioStreamReader() {
    if (m_handle)
        fclose(static_cast<_iobuf *>(m_handle));
}

int hkStdioStreamReader::read(void *apBuffer, int aiValue) {
    unsigned __int64 uiFread = fread(apBuffer, 1, aiValue, static_cast<_iobuf *>(m_handle));
    if (static_cast<int>(static_cast<unsigned int>(uiFread)) <= 0)
        m_isOk = false;
    return uiFread;
}

hkBool hkStdioStreamReader::isOk() const {
    return m_isOk;
}

hkResult hkStdioStreamReader::seek(int aiValue, hkSeekableStreamReader::SeekWhence aeSeekWhence) {
    if (fseek(static_cast<_iobuf *>(m_handle), aiValue, aeSeekWhence) == 0) {
        m_isOk = true;
        return hkResult(HK_SUCCESS);
    }
    m_isOk = false;
    return hkResult(HK_FAILURE);
}

int hkStdioStreamReader::tell() const {
    return ftell(static_cast<_iobuf *>(m_handle));
}
