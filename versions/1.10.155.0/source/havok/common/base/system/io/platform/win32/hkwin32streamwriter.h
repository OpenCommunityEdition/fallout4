#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
class hkWin32StreamWriter;
struct hkResult;

class hkWin32StreamWriter : public hkStreamWriter {
public:
    typedef void *HANDLE;
    static hkWin32StreamWriter *open(const char *, int);
    hkWin32StreamWriter(void *);
    virtual ~hkWin32StreamWriter();
    void close();
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const { return hkBool(true); }
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
protected:
    void *m_handle;
};
