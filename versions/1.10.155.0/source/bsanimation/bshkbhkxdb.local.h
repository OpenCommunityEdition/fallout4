#pragma once
#include "bssystem/bstsmartpointer.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
struct hkResult;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }
namespace BShkbHkxDB { class StreamAdaptor; }

namespace BShkbHkxDB {

enum LoadStateBits {
    LS_WANT_POPULATE_HANDLES,
    LS_POPULATE_HANDLES,
    LS_HAVE_HANDLES,
    LS_INITING,
    LS_INITED,
};

class StreamAdaptor : public hkStreamReader {
public:
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const { return uiStreamPos; }
    virtual hkBool seekTellSupported() const;
    virtual int sysGetFileSize();
private:
    StreamAdaptor(const BShkbHkxDB::StreamAdaptor & arpStream);
    StreamAdaptor();
public:
    StreamAdaptor(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    virtual ~StreamAdaptor();
    virtual int read(void * apBuf, int aiBytes);
    virtual hkBool isOk() const;
private:
    BShkbHkxDB::StreamAdaptor & operator=(const BShkbHkxDB::StreamAdaptor &);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> pStream;  // 0x10
    unsigned __int64 uiStreamPos;  // 0x18
};

}  // namespace BShkbHkxDB
