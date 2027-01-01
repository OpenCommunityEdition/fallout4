#include "f4_common.h"
#include <new>
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>
#include <algorithm>

// @f4 0x142610930
// ?resize@?$FixedString@D$0CJ@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142610940 {
// detail_FixedString_resize: 154 bytes.  // src: reasoned (DynFixedString family; sibling 0x1426123e0)
// Resize a fixed-capacity (0x28) string to n bytes.

typedef struct {
    void*  m_p;
    size_t m_len;
    char   m_buf[0x28];
} D;

void detail_FixedString_resize(D* self, size_t n)
{
    size_t cap = 0x28;
    const size_t& clamped = std::min(n, cap);
    if (clamped > cap) {
        memcpy(0, self->m_buf, self->m_len + 1);
    } else if (clamped > self->m_len) {
        memset(self->m_buf + self->m_len, 0, clamped - self->m_len + 1);
    } else {
        self->m_buf[clamped] = 0;
    }

    self->m_len = clamped;
}
}   // namespace f4m_142610940
