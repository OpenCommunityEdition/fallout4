#pragma once
#include "bsresource/bsresourceconstants.h"

namespace BSResource { class StreamBase; struct Info; }

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
private:
    virtual BSResource::ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned __int64 DoGetKey() const;
    virtual BSResource::ErrorCode DoGetInfo(BSResource::Info &);
protected:
    StreamBase(const BSResource::StreamBase & arRhs);
public:
    StreamBase(unsigned int auiTotalSize, bool abWritable);
    StreamBase();
    unsigned int QTotalSize() const;
    unsigned int IncRef();
    unsigned int DecRef();
    unsigned int QFlags() const;
    unsigned int QWritable() const;
    void OrUserFlags(unsigned int);
    void AndUserFlags(unsigned int);
    BSResource::ErrorCode Open(bool abBuffered, bool abFullReadHint);
    void Close();
    BSResource::ErrorCode GetInfo(BSResource::Info & arResult);
    unsigned __int64 GetKey() const;
protected:
    void SetTotalSize(unsigned int auiTotalSize);
private:
    const BSResource::StreamBase & operator=(const BSResource::StreamBase &);
    unsigned int uiTotalSize;  // 0x8
    unsigned int uiFlags;  // 0xc
};

}  // namespace BSResource
