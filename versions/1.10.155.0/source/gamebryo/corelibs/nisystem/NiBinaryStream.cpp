#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBinaryStream::NiBinaryStream() {
    m_uiAbsoluteCurrentPos = 0;
}

NiBinaryStream::~NiBinaryStream() {
}

void NiBinaryStream::GetBufferInfo(NiBinaryStream::BufferInfo &aInfo) {
    aInfo.pvBuffer = 0;
    aInfo.uiTotalSize = 0;
    aInfo.uiBufferAllocSize = 0;
    aInfo.uiBufferReadSize = 0;
    aInfo.uiBufferPos = 0;
    aInfo.uiStreamPos = 0;
}

unsigned __int64 NiBinaryStream::GetLine(char *pBuffer, unsigned __int64 uiMaxBytes) {
    unsigned __int64 uiBytesRead = 0;
    unsigned __int64 i = 0;
    while (i + 1 < uiMaxBytes) {
        char c;
        unsigned __int64 read = Read(&c, 1);
        uiBytesRead += read;
        if (read != 1 || c == '\n')
            break;
        if (c != '\r')
            pBuffer[i++] = c;
    }
    pBuffer[i] = '\0';
    return uiBytesRead;
}

unsigned __int64 NiBinaryStream::PutS(const char *pBuffer) {
    __int64 iValue = 0;
    char iValue2 = *pBuffer;
    while (true) {
        if (iValue2 == '\0')
            return iValue;
        unsigned __int64 i = DoWrite(pBuffer, 1);
        pBuffer = &pBuffer[1];
        m_uiAbsoluteCurrentPos = m_uiAbsoluteCurrentPos + i;
        if (i != 1)
            break;
        iValue = iValue + 1;
        iValue2 = *pBuffer;
    }
    return iValue;
}

unsigned __int64 NiBinaryStream::GetPosition() const {
    return m_uiAbsoluteCurrentPos;
}
