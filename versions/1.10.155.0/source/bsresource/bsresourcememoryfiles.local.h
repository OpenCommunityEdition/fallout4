#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class MemoryFileBuffer; class MemoryFileStream; struct Info; }

namespace BSResource {

class MemoryFileBuffer : public BSIntrusiveRefCounted {
public:
    MemoryFileBuffer(unsigned __int64 aiSize, const BSFixedString & arName);
    ~MemoryFileBuffer();
    void * QData();
    unsigned __int64 QSize() const;
    const BSFixedString & QName() const;
private:
    unsigned __int64 iSize;  // 0x8
    BSFixedString Name;  // 0x10
};

class MemoryFileStream : public BSResource::Stream {
    MemoryFileStream();
protected:
    MemoryFileStream(const BSResource::MemoryFileStream & arRhs);
public:
    MemoryFileStream(const BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> & arRhs);
    virtual ~MemoryFileStream();
private:
    const BSResource::MemoryFileStream & operator=(const BSResource::MemoryFileStream &);
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    virtual BSResource::ErrorCode DoOpen();
    virtual BSResource::ErrorCode DoRead(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiRead) const;
    virtual BSResource::ErrorCode DoReadAt(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 & auiRead) const;
    virtual BSResource::ErrorCode DoSeek(__int64 aiOffset, BSResource::SeekMode aeWhence, unsigned __int64 & auiPos) const;
    virtual BSResource::ErrorCode DoWrite(const void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiWrite) const;
    virtual void DoClose();
    virtual bool DoGetName(BSFixedString & arResult) const;
    virtual BSResource::ErrorCode DoGetInfo(BSResource::Info & arResult);
    BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> spBuffer;  // 0x10
    unsigned __int64 uiFilePos;  // 0x18
};

}  // namespace BSResource
