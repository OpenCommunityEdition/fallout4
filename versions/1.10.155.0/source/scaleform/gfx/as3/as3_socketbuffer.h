#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"

namespace Scaleform { template <int T, int U, int V> struct ArrayConstPolicy; }

namespace Scaleform {

namespace GFx {

namespace AS3 {

class SocketBuffer : public Scaleform::File {
public:
    typedef Scaleform::ArrayConstPolicy<0, 4, 1> NeverShrinkPolicy;
    virtual const char * GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual bool Flush();
    virtual bool Close();
    void Write(Scaleform::File &) const;
    virtual int Write(const unsigned char *, int);
    void Read(Scaleform::File &);
    virtual int Read(unsigned char *, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual int Seek(int, int);
    virtual int SeekToBegin();
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(Scaleform::File *, int);
    void Append(const unsigned char *, unsigned __int64);
    const unsigned char * GetBuffer() const;
    unsigned __int64 GetBufferSize() const;
    void Clear();
    void DiscardReadBytes();
    int GetReadPosition();
private:
    Scaleform::ArrayLH<unsigned char, 327, Scaleform::ArrayConstPolicy<0, 4, 1> > Data;  // 0x10
    int readPosition;  // 0x28
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
