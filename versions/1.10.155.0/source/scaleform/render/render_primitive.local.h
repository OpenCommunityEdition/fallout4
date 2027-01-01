#pragma once

namespace Scaleform {

namespace Render {

struct FillTypeMergeInfo {
    unsigned char F0;  // 0x0
    unsigned char F1;  // 0x1
    unsigned char MergeFlags;  // 0x2
    unsigned char Result;  // 0x3
};

}  // namespace Render

}  // namespace Scaleform
