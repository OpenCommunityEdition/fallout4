#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

bool NiFile::DefaultFileAccessFunc(const char *pcName, NiFile::OpenMode eMode) {
    NiFile kFile(pcName, eMode, 0);
    bool open = kFile.m_bGood;
    return open;
}

NiFile::operator bool() const {
    return m_bGood;
}

void NiFile::Seek(__int64 iNumBytes) {
    Seek(iNumBytes, ms_iSeekCur);
}

char * NiFile::GetBuffer() {
    return m_pBuffer;
}

void NiFile::GetBufferInfo(NiBinaryStream::BufferInfo &aInfo) {
    aInfo.pvBuffer = m_pBuffer;
    unsigned __int64 uiValue = GetFileSize();
    aInfo.uiTotalSize = uiValue;
    aInfo.uiBufferAllocSize = m_uiBufferAllocSize;
    aInfo.uiBufferReadSize = m_uiBufferReadSize;
    aInfo.uiBufferPos = m_uiPos;
    aInfo.uiStreamPos = GetPosition();
}
