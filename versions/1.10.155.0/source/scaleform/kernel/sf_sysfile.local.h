#pragma once
#include "scaleform/kernel/sf_file.h"

namespace Scaleform {

class UnopenedFile : public Scaleform::File {
public:
    virtual bool CloseCancel();
    UnopenedFile();
    virtual ~UnopenedFile();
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
};

}  // namespace Scaleform
