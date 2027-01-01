#include <string.h>
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

NiMemStream::NiMemStream() {
    m_uiAllocSize = 1024;
    char *callResult2 = static_cast<char *>(_NiMalloc(1024));
    m_pBuffer = callResult2;
    m_uiPos = 0;
    m_uiEnd = 0;
    m_bUserMemory = false;
    m_bFreeze = false;
}

NiMemStream::~NiMemStream() {
    if (!m_bUserMemory && !m_bFreeze)
        _NiFree(m_pBuffer);
}

NiMemStream::operator bool() const {
    return true;
}

unsigned __int64 NiMemStream::DoRead(void *pBuffer, unsigned __int64 uiBytes) {
    unsigned __int64 uiUnreadBytes = m_uiEnd - m_uiPos;
    if (uiBytes > uiUnreadBytes)
        uiBytes = uiUnreadBytes;
    char *src = &m_pBuffer[m_uiPos];
    BSmemcpy(pBuffer, uiBytes, src, uiBytes);
    m_uiPos += uiBytes;
    return uiBytes;
}

void *NiMemStream::Str() {
    char *object = m_pBuffer;
    m_bFreeze = true;
    return object;
}

void NiMemStream::Freeze(bool bFreeze) {
    m_bFreeze = bFreeze;
}

void NiMemStream::Seek(__int64 iNumBytes) {
    unsigned __int64 target = m_uiPos + iNumBytes;
    if (static_cast<__int64>(target) >= 0 && target < m_uiAllocSize) {
        m_uiPos = target;
        m_uiAbsoluteCurrentPos = target;
    }
}

void NiMemStream::GetBufferInfo(NiBinaryStream::BufferInfo &aInfo) {
    aInfo.pvBuffer = m_pBuffer;
    aInfo.uiTotalSize = m_uiEnd;
    aInfo.uiBufferAllocSize = m_uiEnd;
    aInfo.uiBufferReadSize = m_uiEnd;
    aInfo.uiBufferPos = m_uiPos;
    aInfo.uiStreamPos = m_uiPos;
}
