#pragma once

class NiBinaryStream {
public:
    struct BufferInfo {
        BufferInfo()
            : pvBuffer(0), uiTotalSize(0), uiBufferAllocSize(0), uiBufferReadSize(0), uiBufferPos(0), uiStreamPos(0) {}
        ~BufferInfo() {}
        void *pvBuffer;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiBufferAllocSize;
        unsigned __int64 uiBufferReadSize;
        unsigned __int64 uiBufferPos;
        unsigned __int64 uiStreamPos;
    };
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo &aInfo);
protected:
    virtual unsigned __int64 DoRead(void *, unsigned __int64) = 0;
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64) = 0;
public:
    NiBinaryStream();
    unsigned __int64 GetLine(char *pBuffer, unsigned __int64 uiMaxBytes);
    unsigned __int64 PutS(const char *pBuffer);
    unsigned __int64 Read(void *pvBuffer, unsigned __int64 uiBytes);
    unsigned __int64 Write(const void *pvBuffer, unsigned __int64 uiBytes);
protected:
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

inline unsigned __int64 NiBinaryStream::Read(void *pvBuffer, unsigned __int64 uiBytes) {
    unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
    m_uiAbsoluteCurrentPos += uiBytesRead;
    return uiBytesRead;
}

inline unsigned __int64 NiBinaryStream::Write(const void *pvBuffer, unsigned __int64 uiBytes) {
    unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
    m_uiAbsoluteCurrentPos += uiBytesWritten;
    return uiBytesWritten;
}

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream &binstream, T &value) {
    binstream.Read(&value, sizeof(T));
}

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream &binstream, T *value, unsigned int uiNumEls) {
    binstream.Read(value, sizeof(T) * uiNumEls);
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream &binstream, T &value) {
    binstream.Write(&value, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream &binstream, T *value, unsigned int uiNumEls) {
    binstream.Write(value, sizeof(T) * uiNumEls);
}
