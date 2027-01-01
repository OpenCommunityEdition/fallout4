#pragma once
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStdioStreamReader;
struct hkResult;

class hkStdioStreamReader : public hkSeekableStreamReader {
public:
    static hkStdioStreamReader *open(const char *);
    hkStdioStreamReader(void *);
    virtual ~hkStdioStreamReader();
    virtual int read(void *, int);
    virtual hkBool isOk() const;
    virtual int peek(void *, int);
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const;
protected:
    void *m_handle;
    hkBool m_isOk;
};
