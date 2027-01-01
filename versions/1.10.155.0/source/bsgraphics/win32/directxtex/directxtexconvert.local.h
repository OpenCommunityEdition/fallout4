#pragma once
#include <dxgiformat.h>

namespace DirectX {

struct ConvertData {
    DXGI_FORMAT format;  // 0x0
    unsigned __int64 datasize;  // 0x8
    unsigned long flags;  // 0x10
};

}  // namespace DirectX
