#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x1426443e0
// ??4?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1426443f0 {
struct FixedString128;
struct FixedString48;
void detail_FixedString_Append(FixedString128*, const wchar_t*, size_t);
void std_vector_op_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString_1426443f0 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_1426443f0* detail_FixedString_op_assign(WideString_1426443f0* self, WideString_1426443f0* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_op_assign(self, other);
        self->m_length = other->m_length;
    } else {
        detail_FixedString_Append(reinterpret_cast<FixedString128*>((FixedString48*)self), other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_1426443f0
