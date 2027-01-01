#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x1426442c0
// ??4?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_1426442d0 {
struct BnetBuffer_1426442d0;
void detail_FixedString_Append(BnetBuffer_1426442d0* self);
struct BnetBuffer_1426442d0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426442d0& Reset();
};
BnetBuffer_1426442d0& BnetBuffer_1426442d0::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_1426442d0
