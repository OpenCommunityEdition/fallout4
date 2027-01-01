#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644cd0
// ??8?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEBA_NAEBV0123@@Z
namespace f4m_142644ce0 {
// src: reasoned name unknown; kept as the placeholder.
// Equality of two wide strings with small-buffer storage: same length, then the same characters.

int impl_StringUtil_Compare(const wchar_t* left, const wchar_t* right, size_t count);

struct WideString142644ce0
{
    wchar_t* heapBegin;
    void* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t local[1];

    const wchar_t* Data() const
    {
        const wchar_t* data = heapBegin;
        if ((size_t)(heapEnd - heapBegin) <= 0)
            data = local;
        return data;
    }

    bool detail_FixedString_op_equals(const WideString142644ce0& other) const;
};

bool WideString142644ce0::detail_FixedString_op_equals(const WideString142644ce0& other) const
{
    if (length == other.length && impl_StringUtil_Compare(Data(), other.Data(), std::min(length + 1, other.length + 1)) == 0)
        return true;
    return false;
}
}   // namespace f4m_142644ce0
