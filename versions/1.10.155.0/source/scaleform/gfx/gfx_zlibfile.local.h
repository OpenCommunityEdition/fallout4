#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { class File; }

namespace Scaleform {

namespace GFx {

class ZLibFileImpl : public Scaleform::NewOverrideBase<2> {
public:
    enum ZLibConstants {
        ZLib_BuffSize = 0x1000,
        ZLib_BacktrackSize = 0x1000,
    };
    ZLibFileImpl(Scaleform::File *);
    ~ZLibFileImpl();
    void Reset();
    int Inflate(void *, int);
    int SetPosition(int);
    int InflateFromStream(void *, int);
    void RewindUnusedBytes();
    Scaleform::Ptr<Scaleform::File> pIn;  // 0x0
    z_stream_s ZStream;  // 0x8
    int InitialStreamPos;  // 0x60
    int LogicalStreamPos;  // 0x64
    bool AtEofFlag;  // 0x68
    int ErrorCode;  // 0x6c
    int UserPos;  // 0x70
    int BacktrackTail;  // 0x74
    int BacktrackSize;  // 0x78
    unsigned char BacktrackBuffer[4096];  // 0x7c
    unsigned char DataBuffer[4096];  // 0x107c
};

}  // namespace GFx

}  // namespace Scaleform
