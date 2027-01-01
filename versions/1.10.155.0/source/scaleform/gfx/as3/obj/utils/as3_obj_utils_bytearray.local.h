#pragma once
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform {

namespace GFx {

namespace AS3 {

class ZStream {
public:
    ZStream();
    ~ZStream();
    void SetInput(const unsigned char *, unsigned long);
    int GetAvailInput() const;
    bool Decompress();
    int DecompressWithStatus();
    void SetOutput(unsigned char *, unsigned long);
    unsigned char * GetOutput() const;
    int GetAvailOutput() const;
    int GetTotalOutput() const;
private:
    z_stream_s Stream;  // 0x0
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
