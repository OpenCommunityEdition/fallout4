#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>

// @f4 0x141fa3960
// hkArrayBase<hkQuaternionf>::operator[]   hkarray.inl:20
namespace f4m_141fa3970 {
struct Table_141fa3970
{
    void* data;
};

void* hkArrayBase_op_at(Table_141fa3970* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141fa3970
