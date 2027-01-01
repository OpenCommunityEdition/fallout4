#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x1426443b0
// ??4?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1426443c0 {
struct BnetBuffer_1426443c0;
void detail_FixedString_Append(BnetBuffer_1426443c0* self);
struct BnetBuffer_1426443c0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426443c0& Reset();
};
BnetBuffer_1426443c0& BnetBuffer_1426443c0::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_1426443c0
