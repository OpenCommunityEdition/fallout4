#pragma once
#include <string.h>
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSEventFlag;

namespace BSResource {

class AsyncStream;
class ICacheDriveOp;

// A resource to read or write from one place to the next.
class Stream : public StreamBase {
public:
    Stream() {}
    Stream(unsigned int auiTotalSize, bool abWritable) : StreamBase(auiTotalSize, abWritable) {}
    virtual ~Stream() {}

    unsigned int QBuffered() const { return QFlags() & SF_BUFFERED; }
    unsigned int QFullReadHint() const { return QFlags() & SF_FULL_READ_HINT; }

    void Clone(BSTSmartPointer<Stream> &aspResult) const { DoClone(aspResult); }
    ErrorCode CreateAsync(BSTSmartPointer<AsyncStream> &arspResult) const { return DoCreateAsync(arspResult); }

    ErrorCode Open(bool abBuffered, bool abFullReadHint) { return StreamBase::Open(abBuffered, abFullReadHint); }

    ErrorCode Read(void *__restrict apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead) const {
        return QWritable() ? EC_UNSUPPORTED : DoRead(apBuffer, auiBytes, auiRead);
    }
    ErrorCode ReadAt(void *__restrict apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiRead) const {
        return QWritable() ? EC_UNSUPPORTED : DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
    }
    ErrorCode Seek(__int64 aiOffset, SeekMode aeWhence, unsigned __int64 &auiPos) const { return DoSeek(aiOffset, aeWhence, auiPos); }
    ErrorCode SetEndOfStream() { return DoSetEndOfStream(); }
    ErrorCode Write(const void *__restrict apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite) const {
        return QWritable() ? DoWrite(apBuffer, auiBytes, auiWrite) : EC_UNSUPPORTED;
    }

    ErrorCode PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const {
        return QWritable() ? EC_UNSUPPORTED : DoPrefetchAt(auiBytes, auiPos, auiPriority);
    }
    ErrorCode PrefetchAll(unsigned int auiPriority) const { return QWritable() ? EC_UNSUPPORTED : DoPrefetchAll(auiPriority); }

    // Reads in the background: the stream writes the awaited value to the tag when the read is complete.
    ErrorCode StartTaggedPrioritizedRead(void *__restrict apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset,
                                         unsigned int auiPriority, volatile unsigned int *apuiCompletionTagOut,
                                         unsigned int &aruiCompletionTagWaitValue, BSEventFlag *apEventFlag) const {
        return QWritable() ? EC_UNSUPPORTED
                           : DoStartTaggedPrioritizedRead(apBuffer, auiBytes, auiOffset, auiPriority, apuiCompletionTagOut,
                                                          aruiCompletionTagWaitValue, apEventFlag);
    }
    ErrorCode WaitTags(volatile unsigned int *apuiCompletionTag, unsigned int auiCompletionTagWaitValue, BSEventFlag *apEventFlag) const {
        return DoWaitTags(apuiCompletionTag, auiCompletionTagWaitValue, apEventFlag);
    }

    bool GetName(BSFixedString &arResult) const { return DoGetName(arResult); }
    bool QTaggedPrioritizedReadSupported() const { return DoQTaggedPrioritizedReadSupported(); }
    ErrorCode CreateOp(BSTSmartPointer<ICacheDriveOp> &aspResult, const char *apCacheAsName) const {
        return DoCreateOp(aspResult, apCacheAsName);
    }
    bool GetIsFromArchive() const { return DoGetIsFromArchive(); }

protected:
    Stream(const Stream &arRhs) : StreamBase(arRhs) {}

private:
    virtual void DoClone(BSTSmartPointer<Stream> &) const = 0;
    virtual ErrorCode DoRead(void *__restrict, unsigned __int64, unsigned __int64 &) const = 0;
    virtual ErrorCode DoReadAt(void *__restrict, unsigned __int64, unsigned __int64, unsigned __int64 &) const { return EC_UNSUPPORTED; }
    virtual ErrorCode DoWrite(const void *__restrict, unsigned __int64, unsigned __int64 &) const = 0;
    virtual ErrorCode DoSeek(__int64, SeekMode, unsigned __int64 &) const = 0;
    virtual ErrorCode DoSetEndOfStream() { return EC_UNSUPPORTED; }
    virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const { return EC_UNSUPPORTED; }
    virtual ErrorCode DoStartTaggedPrioritizedRead(void *__restrict, unsigned __int64, unsigned __int64, unsigned int,
                                                   volatile unsigned int *, unsigned int &, BSEventFlag *) const {
        return EC_UNSUPPORTED;
    }
    virtual ErrorCode DoWaitTags(volatile unsigned int *, unsigned int, BSEventFlag *) const { return EC_UNSUPPORTED; }
    virtual ErrorCode DoPrefetchAll(unsigned int) const { return EC_UNSUPPORTED; }
    virtual bool DoGetName(BSFixedString &arResult) const {
        arResult = BSFixedString(0);
        return false;
    }
    virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream> &) const { return EC_UNSUPPORTED; }
    virtual bool DoQTaggedPrioritizedReadSupported() const { return false; }
    virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp> &, const char *) const { return EC_UNSUPPORTED; }
    virtual bool DoGetIsFromArchive() const { return false; }

    const Stream &operator=(const Stream &);
};

// A buffer over a stream, for reading or writing small parts. Access has the type of the stream and how to read, write and seek it.
template <class Access>
struct StreamBuffer : public Access {
public:
    enum StateFlags {
        SF_LOCKED = 1,
        SF_WRITEABLE = 2
    };
    typedef Access StreamAccess;
    typedef typename Access::StreamType StreamType;

    unsigned int QWritable() const { return uiFlags & SF_WRITEABLE; }
    ErrorCode Flush();

private:
    void GetBufferState(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition);
    StreamBuffer(const StreamBuffer<Access> &);
    StreamBuffer();

public:
    StreamBuffer(StreamType &arStream, void *apBuffer, unsigned int auiBufferSize, bool abWritable) :
        rStream(arStream), uiStartPosInStream(0), uiEndPosInStream(0), uiPosInStream(0), uiBufferSize(auiBufferSize), pBuffer(apBuffer),
        uiFlags(abWritable ? SF_WRITEABLE : 0) {}
    ~StreamBuffer() { Flush(); }

    unsigned int QSize() const { return uiBufferSize; }

    ErrorCode LockAtRead(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition);
    ErrorCode LockAtWrite(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition);
    ErrorCode Fill(void *&apBuffer, unsigned __int64 &auiAvailBytes);
    void Unlock() { uiFlags &= ~SF_LOCKED; }

    ErrorCode ReadAt(void *apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes, unsigned __int64 &auiRead);
    ErrorCode WriteAt(const void *apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes, unsigned __int64 &auiWrite);

private:
    const StreamBuffer<Access> &operator=(const StreamBuffer<Access> &);

    StreamType &rStream;
    unsigned __int64 uiStartPosInStream;
    unsigned __int64 uiEndPosInStream;
    unsigned __int64 uiPosInStream;
    unsigned int uiBufferSize;
    void *pBuffer;
    unsigned int uiFlags;
};

template <class Access>
ErrorCode StreamBuffer<Access>::Flush() {
    ErrorCode eResult = EC_UNSUPPORTED;
    if (QWritable()) {
        eResult = EC_NONE;
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream) {
            unsigned __int64 uiWritten = 0;
            eResult = Access::Write(rStream, pBuffer, uiPosInStream - uiStartPosInStream, uiWritten);
        }
    }
    return eResult;
}

template <class Access>
void StreamBuffer<Access>::GetBufferState(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition) {
    if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream) {
        apBuffer = static_cast<char *>(pBuffer) - uiStartPosInStream + auiPosition;
        auiAvailBytes = uiEndPosInStream - auiPosition;
    } else {
        auiAvailBytes = 0;
    }
}

template <class Access>
ErrorCode StreamBuffer<Access>::LockAtRead(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition) {
    ErrorCode eResult = EC_NONE;
    uiFlags |= SF_LOCKED;
    if (uiEndPosInStream == uiStartPosInStream || auiPosition < uiStartPosInStream || auiPosition >= uiEndPosInStream) {
        unsigned __int64 uiAligned = auiPosition - auiPosition % uiBufferSize;
        if (uiAligned < uiStartPosInStream || uiAligned >= uiEndPosInStream) {
            unsigned __int64 uiRead = 0;
            eResult = Access::ReadAt(rStream, pBuffer, uiBufferSize, uiAligned, uiRead);
            if (eResult == EC_NONE) {
                if (uiRead) {
                    uiStartPosInStream = uiAligned;
                    uiPosInStream = uiAligned + uiRead;
                    uiEndPosInStream = uiPosInStream;
                }
            } else {
                __int64 iOffset = uiAligned - uiPosInStream;
                if (iOffset) {
                    eResult = Access::MovePosition(rStream, iOffset, uiPosInStream);
                    if (eResult != EC_NONE)
                        return eResult;
                }
                eResult = Access::Read(rStream, pBuffer, uiBufferSize, uiRead);
                if (uiRead) {
                    uiStartPosInStream = uiPosInStream;
                    uiPosInStream += uiRead;
                    uiEndPosInStream = uiPosInStream;
                }
            }
        }
    }
    if (eResult == EC_NONE)
        GetBufferState(apBuffer, auiAvailBytes, auiPosition);
    return eResult;
}

template <class Access>
ErrorCode StreamBuffer<Access>::LockAtWrite(void *&apBuffer, unsigned __int64 &auiAvailBytes, unsigned __int64 auiPosition) {
    ErrorCode eResult = EC_NONE;
    uiFlags |= SF_LOCKED;
    if (auiPosition < uiStartPosInStream || uiEndPosInStream <= auiPosition) {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream) {
            unsigned __int64 uiWritten = 0;
            eResult = Access::Write(rStream, pBuffer, uiPosInStream - uiStartPosInStream, uiWritten);
            if (eResult != EC_NONE)
                return eResult;
        }
        if (auiPosition != uiEndPosInStream) {
            unsigned __int64 uiInBuffer = auiPosition % uiBufferSize;
            unsigned __int64 uiAligned = auiPosition - uiInBuffer;
            __int64 iOffset = uiAligned - uiPosInStream;
            if (iOffset) {
                eResult = Access::MovePosition(rStream, iOffset, uiPosInStream);
                if (eResult == EC_NONE && uiInBuffer) {
                    // What is before the position must be in the buffer: it is written again with the rest.
                    unsigned __int64 uiRead = 0;
                    eResult = Access::ReadAt(rStream, pBuffer, uiBufferSize, uiPosInStream, uiRead);
                    if (eResult != EC_NONE) {
                        eResult = Access::Read(rStream, pBuffer, uiBufferSize, uiRead);
                        if (eResult == EC_NONE && uiRead)
                            eResult = Access::MovePosition(rStream, -static_cast<__int64>(uiRead), uiAligned);
                    }
                }
                uiPosInStream = auiPosition;
                uiStartPosInStream = uiAligned;
                uiEndPosInStream = uiAligned + uiBufferSize;
            }
        } else {
            uiStartPosInStream = uiPosInStream;
            uiEndPosInStream = uiPosInStream + uiBufferSize;
        }
    }
    if (eResult == EC_NONE)
        GetBufferState(apBuffer, auiAvailBytes, auiPosition);
    return eResult;
}

template <class Access>
ErrorCode StreamBuffer<Access>::Fill(void *&apBuffer, unsigned __int64 &auiAvailBytes) {
    unsigned __int64 uiRead = 0;
    ErrorCode eResult = Access::ReadAt(rStream, pBuffer, uiBufferSize, uiPosInStream, uiRead);
    if (eResult != EC_NONE)
        eResult = Access::Read(rStream, pBuffer, uiBufferSize, uiRead);
    auiAvailBytes = static_cast<unsigned int>(uiRead);
    apBuffer = pBuffer;
    if (uiRead) {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream += uiRead;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}

template <class Access>
ErrorCode StreamBuffer<Access>::ReadAt(void *apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes, unsigned __int64 &auiRead) {
    if (uiBufferSize == 0) {
        auiRead = 0;
        return EC_NONE;
    }
    char *pDest = static_cast<char *>(apBuffer);
    unsigned __int64 uiTotal = 0;
    unsigned __int64 uiNow = 0;
    unsigned __int64 uiAvailable = 0;
    void *pSource = 0;
    ErrorCode eResult = LockAtRead(pSource, uiAvailable, auiPosition);
    uiNow = uiAvailable < auiBytes ? uiAvailable : auiBytes;
    while (eResult == EC_NONE && uiNow && auiBytes) {
        if (uiAvailable) {
            memcpy_s(pDest, static_cast<unsigned int>(auiBytes), pSource, uiNow);
            pDest += uiNow;
            uiTotal += uiNow;
            auiBytes -= uiNow;
            uiAvailable = 0;
        } else if (auiBytes >= uiBufferSize) {
            unsigned __int64 uiDirect = auiBytes - auiBytes % uiBufferSize;
            eResult = Access::ReadAt(rStream, pDest, uiDirect, uiPosInStream, uiNow);
            if (eResult != EC_NONE)
                eResult = Access::Read(rStream, pDest, uiDirect, uiNow);
            uiPosInStream += uiNow;
            pDest += uiNow;
            uiTotal += uiNow;
            auiBytes -= uiNow;
        } else {
            eResult = Fill(pSource, uiAvailable);
            uiNow = uiAvailable < auiBytes ? uiAvailable : auiBytes;
        }
    }
    Unlock();
    auiRead = uiTotal;
    return eResult;
}

template <class Access>
ErrorCode StreamBuffer<Access>::WriteAt(const void *apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes,
                                        unsigned __int64 &auiWrite) {
    const char *pSource = static_cast<const char *>(apBuffer);
    unsigned __int64 uiTotal = 0;
    unsigned __int64 uiNow = 0;
    unsigned __int64 uiAvailable = 0;
    void *pDest = 0;
    ErrorCode eResult = LockAtWrite(pDest, uiAvailable, auiPosition);
    while (eResult == EC_NONE && auiBytes) {
        if (uiAvailable) {
            uiNow = uiAvailable < auiBytes ? uiAvailable : auiBytes;
            memcpy_s(pDest, static_cast<unsigned int>(uiAvailable), pSource, uiNow);
            uiPosInStream += uiNow;
            pSource += uiNow;
            uiTotal += uiNow;
            auiBytes -= uiNow;
            uiAvailable -= static_cast<unsigned int>(uiNow);
        } else {
            unsigned __int64 uiWritten = 0;
            eResult = Access::Write(rStream, pBuffer, uiBufferSize, uiWritten);
            uiAvailable = uiBufferSize;
            uiStartPosInStream = uiPosInStream;
            uiEndPosInStream = uiPosInStream + uiAvailable;
            if (eResult == EC_NONE && auiBytes >= uiAvailable) {
                unsigned __int64 uiDirect = auiBytes - auiBytes % uiAvailable;
                if (uiDirect) {
                    eResult = Access::Write(rStream, pSource, uiDirect, uiNow);
                    if (eResult == EC_NONE) {
                        uiPosInStream += uiNow;
                        pSource += uiNow;
                        uiTotal += uiNow;
                        auiBytes -= uiNow;
                        if (uiNow == uiDirect) {
                            uiAvailable = uiBufferSize;
                            uiStartPosInStream = uiPosInStream;
                            uiEndPosInStream = uiPosInStream + uiAvailable;
                        } else {
                            uiStartPosInStream = uiPosInStream - uiPosInStream % uiBufferSize;
                            uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                            uiAvailable = static_cast<unsigned int>(uiEndPosInStream - uiPosInStream);
                        }
                    }
                }
            }
            pDest = static_cast<char *>(pBuffer) + (uiPosInStream - uiStartPosInStream);
        }
    }
    Unlock();
    auiWrite = uiTotal;
    return eResult;
}

}  // namespace BSResource
