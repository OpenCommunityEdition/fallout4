#pragma once

class NiBinaryStream {
public:
    struct BufferInfo {
        BufferInfo();
        ~BufferInfo();
        void * pvBuffer;  // 0x0
        unsigned __int64 uiTotalSize;  // 0x8
        unsigned __int64 uiBufferAllocSize;  // 0x10
        unsigned __int64 uiBufferReadSize;  // 0x18
        unsigned __int64 uiBufferPos;  // 0x20
        unsigned __int64 uiStreamPos;  // 0x28
    };
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo & aInfo);
protected:
    virtual unsigned __int64 DoRead(void *, unsigned __int64) = 0;
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64) = 0;
public:
    NiBinaryStream();
    unsigned __int64 GetLine(char * pBuffer, unsigned __int64 uiMaxBytes);
    unsigned __int64 PutS(const char * pBuffer);
    unsigned __int64 Read(void * pvBuffer, unsigned __int64 uiBytes);
    unsigned __int64 Write(const void * pvBuffer, unsigned __int64 uiBytes);
protected:
    unsigned __int64 m_uiAbsoluteCurrentPos;  // 0x8
};
