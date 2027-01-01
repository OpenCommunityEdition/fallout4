#pragma once
#include "scaleform/kernel/sf_file.h"

struct z_stream_s;
namespace Scaleform { namespace GFx { class ZLibFileImpl; }}

namespace Scaleform {

namespace GFx {

class ZLibFile : public Scaleform::File {
    static int ZLib_InitStream(z_stream_s *, void *, void *, unsigned int);
public:
    ZLibFile(Scaleform::File *);
    virtual ~ZLibFile();
    virtual const char * GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable() { return false; }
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
    Scaleform::GFx::ZLibFileImpl * pImpl;  // 0x10
};

}  // namespace GFx

}  // namespace Scaleform
