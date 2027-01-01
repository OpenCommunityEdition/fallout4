#pragma once
#include <stdio.h>
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform {

class SysErrorModeDisabler {
public:
    SysErrorModeDisabler(const char *);
    ~SysErrorModeDisabler();
private:
    int Disabled;  // 0x0
    unsigned int OldMode;  // 0x4
};

class FILEFile : public Scaleform::File {
public:
    FILEFile(_iobuf *, const char *, int);
    FILEFile(const char *, int, int);
    FILEFile(const Scaleform::String &, int, int);
    FILEFile();
    virtual ~FILEFile();
    virtual const char * GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char *, int);
    virtual int Read(unsigned char *, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(Scaleform::File *, int);
    virtual bool Close();
private:
    void init();
protected:
    Scaleform::String FileName;  // 0x10
    bool Opened;  // 0x18
    _iobuf * fs;  // 0x20
    int OpenFlags;  // 0x28
    int ErrorCode;  // 0x2c
    int LastOp;  // 0x30
};

}  // namespace Scaleform
