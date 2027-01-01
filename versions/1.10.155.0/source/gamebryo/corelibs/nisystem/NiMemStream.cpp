#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

void *_NiMalloc(unsigned __int64);
void _NiFree(void *);

NiMemStream::NiMemStream(const void *pBuffer, unsigned __int64 auiSize) {
    m_pBuffer = (char *)pBuffer;
    m_uiPos = 0;
    m_uiAllocSize = auiSize;
    m_uiEnd = auiSize;
    m_bUserMemory = true;
    m_bFreeze = false;
}

NiMemStream::NiMemStream() : m_uiAllocSize(1024) {
    m_pBuffer = static_cast<char *>(_NiMalloc(1024));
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

unsigned __int64 NiMemStream::DoWrite(const void *pBuffer, unsigned __int64 uiBytes) {
    if (m_bUserMemory)
        return 0;
    unsigned __int64 uiUnwrittenBytes = m_uiAllocSize - m_uiPos;
    if (uiBytes > uiUnwrittenBytes) {
        unsigned __int64 uiNewSize;
        if (uiBytes <= m_uiAllocSize + uiUnwrittenBytes)
            uiNewSize = m_uiAllocSize * 2;
        else
            uiNewSize = m_uiAllocSize - uiUnwrittenBytes + uiBytes;
        char *pNewBuffer = static_cast<char *>(_NiMalloc(uiNewSize));
        BSmemcpy(pNewBuffer, m_uiEnd, m_pBuffer, m_uiEnd);
        _NiFree(m_pBuffer);
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = uiNewSize;
    }
    BSmemcpy(&m_pBuffer[m_uiPos], uiBytes, pBuffer, uiBytes);
    m_uiPos += uiBytes;
    if (m_uiPos > m_uiEnd)
        m_uiEnd = m_uiPos;
    return uiBytes;
}

void *NiMemStream::Str() {
    m_bFreeze = true;
    return m_pBuffer;
}

void NiMemStream::Freeze(bool bFreeze) {
    m_bFreeze = bFreeze;
}

void NiMemStream::Seek(__int64 iNumBytes) {
    if (static_cast<__int64>(m_uiPos + iNumBytes) >= 0 && m_uiPos + iNumBytes < m_uiAllocSize) {
        m_uiPos += iNumBytes;
        m_uiAbsoluteCurrentPos = m_uiPos;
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
