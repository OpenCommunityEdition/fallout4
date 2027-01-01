#include "f4_common.h"
#include <emmintrin.h>


// 1.10.163: 0x14290a030
namespace f4m_14290a030 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_14290a030(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_14290a030
