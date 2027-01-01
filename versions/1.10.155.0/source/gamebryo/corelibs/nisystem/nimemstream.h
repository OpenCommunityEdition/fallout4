#pragma once
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

class NiMemStream : public NiBinaryStream {
public:
    NiMemStream();
    NiMemStream(const void * pBuffer, unsigned __int64 auiSize);
    virtual ~NiMemStream();
    virtual operator bool() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo & aInfo);
    virtual void Seek(__int64 iNumBytes);
    void * Str();
    void Freeze(bool bFreeze);
    unsigned __int64 GetSize() const;
private:
    virtual unsigned __int64 DoRead(void * pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void * pBuffer, unsigned __int64 uiBytes);
protected:
    char * m_pBuffer;  // 0x10
    unsigned __int64 m_uiPos;  // 0x18
    unsigned __int64 m_uiEnd;  // 0x20
    unsigned __int64 m_uiAllocSize;  // 0x28
    bool m_bUserMemory;  // 0x30
    bool m_bFreeze;  // 0x31
};
