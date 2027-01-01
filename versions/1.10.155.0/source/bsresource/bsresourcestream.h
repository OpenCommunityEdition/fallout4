#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestreambase.h"

class BSEventFlag;
class BSFixedString;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class ICacheDriveOp; class Stream; template <class T> struct StreamBuffer; }

namespace BSResource {

class Stream : public BSResource::StreamBase {
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual BSResource::ErrorCode DoRead(void *, unsigned __int64, unsigned __int64 &) const = 0;
    virtual BSResource::ErrorCode DoReadAt(void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const = 0;
    virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64 &) const = 0;
    virtual BSResource::ErrorCode DoSetEndOfStream();
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
    virtual BSResource::ErrorCode DoStartTaggedPrioritizedRead(void *, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int *, unsigned int &, BSEventFlag *) const;
    virtual BSResource::ErrorCode DoWaitTags(volatile unsigned int *, unsigned int, BSEventFlag *) const;
    virtual BSResource::ErrorCode DoPrefetchAll(unsigned int) const;
    virtual bool DoGetName(BSFixedString & arResult) const;
    virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual bool DoQTaggedPrioritizedReadSupported() const;
    virtual BSResource::ErrorCode DoCreateOp(BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount> &, const char *) const;
    virtual bool DoGetIsFromArchive() const;
protected:
    Stream(const BSResource::Stream & arRhs);
public:
    Stream(unsigned int auiTotalSize, bool abWritable);
    Stream();
    virtual ~Stream();
    unsigned int QBuffered() const;
    unsigned int QFullReadHint() const;
    void Clone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const;
    BSResource::ErrorCode CreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    BSResource::ErrorCode Open(bool abBuffered, bool abFullReadHint);
    BSResource::ErrorCode Read(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiRead) const;
    BSResource::ErrorCode ReadAt(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 & auiRead) const;
    BSResource::ErrorCode Seek(__int64 aiOffset, BSResource::SeekMode aeWhence, unsigned __int64 & auiPos) const;
    BSResource::ErrorCode SetEndOfStream();
    BSResource::ErrorCode Write(const void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiWrite) const;
    BSResource::ErrorCode PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;
    BSResource::ErrorCode PrefetchAll(unsigned int auiPriority) const;
    BSResource::ErrorCode StartTaggedPrioritizedRead(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned int auiPriority, volatile unsigned int * apuiCompletionTagOut, unsigned int & aruiCompletionTagWaitValue, BSEventFlag * apEventFlag) const;
    BSResource::ErrorCode WaitTags(volatile unsigned int * apuiCompletionTag, unsigned int auiCompletionTagWaitValue, BSEventFlag * apEventFlag) const;
    bool GetName(BSFixedString & arResult) const;
    bool QTaggedPrioritizedReadSupported() const;
    BSResource::ErrorCode CreateOp(BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount> & aspResult, const char * apCacheAsName) const;
    bool GetIsFromArchive() const;
private:
    const BSResource::Stream & operator=(const BSResource::Stream &);
};

template <class T>
struct StreamBuffer : public DEPENDENT {
    enum StateFlags {
        SF_LOCKED = 1,
        SF_WRITEABLE,
    };
    // TODO typedef DEPENDENT StreamAccess
    // TODO typedef DEPENDENT StreamType
    unsigned int QWritable() const;
    BSResource::ErrorCode Flush();
private:
    void GetBufferState(void *& apBuffer, unsigned __int64 & auiAvailBytes, unsigned __int64 auiPosition);
    StreamBuffer(const BSResource::StreamBuffer<T> &);
    StreamBuffer();
    // TODO StreamBuffer: void StreamBuffer(DEPENDENT &, void *, unsigned int, bool)
public:
    ~StreamBuffer();
    unsigned int QSize() const;
    BSResource::ErrorCode LockAtRead(void *& apBuffer, unsigned __int64 & auiAvailBytes, unsigned __int64 auiPosition);
    BSResource::ErrorCode LockAtWrite(void *& apBuffer, unsigned __int64 & auiAvailBytes, unsigned __int64 auiPosition);
    BSResource::ErrorCode Fill(void *& apBuffer, unsigned __int64 & auiAvailBytes);
    void Unlock();
    BSResource::ErrorCode ReadAt(void * apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes, unsigned __int64 & auiRead);
    BSResource::ErrorCode WriteAt(const void * apBuffer, unsigned __int64 auiPosition, unsigned __int64 auiBytes, unsigned __int64 & auiWrite);
private:
    const BSResource::StreamBuffer<T> & operator=(const BSResource::StreamBuffer<T> &);
    // TODO rStream: its type differs between instantiations, such as ?
    unsigned __int64 uiStartPosInStream;
    unsigned __int64 uiEndPosInStream;
    unsigned __int64 uiPosInStream;
    unsigned int uiBufferSize;
    void * pBuffer;
    unsigned int uiFlags;
};

}  // namespace BSResource
