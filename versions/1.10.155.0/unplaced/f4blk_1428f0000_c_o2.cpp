#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <math.h>
#include <xmmintrin.h>


// 1.10.163: 0x1428fc7f0
namespace f4m_1428fc7f0 {
struct Pair
{
    uint32_t first;
    uint32_t second;
};

Pair* FUN_1428fc7f0(Pair* result, int value)
{
    result->first = 1;
    result->second = 1;
    Pair* current = result;
    int square = value * value;
    for (int outer = 1; outer <= 4; ++outer)
    {
        int inner = 2;
        int other = outer - 2;
        int candidate = other * outer - value;
        for (; inner >= 0; --inner)
        {
            if (candidate >= 0 && candidate < square)
            {
                Pair values;
                values.first = outer;
                values.second = other;
                *current = values;
                square = candidate;
                if (candidate == 0)
                    return current;
            }
            ++other;
            candidate += outer;
        }
    }
    return current;
}
}   // namespace f4m_1428fc7f0
