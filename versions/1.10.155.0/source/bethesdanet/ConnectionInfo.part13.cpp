#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x1426442f0
// ??4?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142644300 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142644300
