#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestreambase.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class Location; }

namespace BSResource {

class AsyncStream : public BSResource::StreamBase {
public:
    struct PacketAlignedBuffer {
        PacketAlignedBuffer(void *apPacketBuffer, unsigned int auiBufferSize) :
            uiResultOffset(0), uiBufferSize(auiBufferSize), pPacketBuffer(apPacketBuffer), uiDataRequestSize(0), uiDataSize(0),
            pDataStart(apPacketBuffer) {}
        PacketAlignedBuffer() : uiResultOffset(0), uiBufferSize(0), pPacketBuffer(0), uiDataRequestSize(0), uiDataSize(0), pDataStart(0) {}
        unsigned __int64 uiResultOffset;
        unsigned int uiBufferSize;
        void *pPacketBuffer;
        unsigned int uiDataRequestSize;
        unsigned int uiDataSize;
        void *pDataStart;
    };
private:
    virtual void DoClone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual BSResource::ErrorCode DoStartRead(void *, unsigned __int64, unsigned __int64) const = 0;
    virtual BSResource::ErrorCode DoStartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *, unsigned __int64, unsigned __int64) const = 0;
    virtual BSResource::ErrorCode DoStartWrite(const void *, unsigned __int64, unsigned __int64) const = 0;
    virtual BSResource::ErrorCode DoTruncate(unsigned __int64) const = 0;
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const {
        return BSResource::EC_UNSUPPORTED;
    }
    virtual BSResource::ErrorCode DoWait(unsigned __int64 &, bool) = 0;
    AsyncStream();
protected:
    AsyncStream(const BSResource::AsyncStream &arRhs);
public:
    AsyncStream(unsigned int auiTotalSize, bool abWritable, unsigned int aMinPacketSize);
    AsyncStream(unsigned int auiTotalSize, bool abWritable, BSResource::Location *aMinPacketSize);
    AsyncStream(BSResource::Location *arRhs);
    virtual ~AsyncStream() {}
    void Clone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &aspResult) const { DoClone(aspResult); }
    BSResource::ErrorCode Open() { return StreamBase::Open(false, false); }
    BSResource::ErrorCode StartRead(void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const {
        if ((QFlags() & 1) != 0)
            return BSResource::EC_UNSUPPORTED;
        return DoStartRead(apBuffer, auiBytes, auiOffset);
    }
    BSResource::ErrorCode StartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const {
        if ((QFlags() & 1) != 0)
            return BSResource::EC_UNSUPPORTED;
        return DoStartPacketAlignedBufferedRead(apBuffer, auiBytes, auiOffset);
    }
    BSResource::ErrorCode StartWrite(const void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const {
        if ((QFlags() & 1) != 0)
            return DoStartWrite(apBuffer, auiBytes, auiOffset);
        return BSResource::EC_UNSUPPORTED;
    }
    BSResource::ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
    BSResource::ErrorCode Truncate(unsigned __int64 auiBytes) const { return DoTruncate(auiBytes); }
    BSResource::ErrorCode Wait(unsigned __int64 &auiTransferred, bool abBlock) { return DoWait(auiTransferred, abBlock); }
    unsigned int QMinPacketSize() const { return uiMinPacketSize; }
private:
    const BSResource::AsyncStream & operator=(const BSResource::AsyncStream &);
protected:
    unsigned int uiMinPacketSize;
};

}  // namespace BSResource
