#pragma once
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

class NiMemStream : public NiBinaryStream {
public:
    NiMemStream();
    NiMemStream(const void *pBuffer, unsigned __int64 auiSize);
    virtual ~NiMemStream();
    virtual operator bool() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo &aInfo);
    virtual void Seek(__int64 iNumBytes);
    void *Str();
    void Freeze(bool bFreeze);
    unsigned __int64 GetSize() const { return m_uiEnd; }
private:
    virtual unsigned __int64 DoRead(void *pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void *pBuffer, unsigned __int64 uiBytes);
protected:
    char *m_pBuffer;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiEnd;
    unsigned __int64 m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};
