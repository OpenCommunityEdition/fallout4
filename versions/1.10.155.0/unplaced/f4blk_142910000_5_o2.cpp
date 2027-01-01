#include "f4_common.h"
#include <xmmintrin.h>


// 1.10.163: 0x142915670
namespace f4m_142915670 {
struct CoverageResult_142915670 {
    uint16_t index;
    uint16_t unk02;
};

struct CoverageTable_142915670 {
    uint64_t unk00;
    uint8_t* bits;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t stride;
};

struct CoverageData_142915670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    CoverageTable_142915670* table;
    int32_t count;
};

struct CoverageInner_142915670 {
    CoverageData_142915670* data;
};

struct CoverageMap_142915670 {
    CoverageInner_142915670* inner;
    uint8_t unk08[0x48];
    uint16_t* output;
    uint8_t unk58[0x680];
    CoverageResult_142915670 results[40];
    int32_t count;
    int32_t cachedValue;
};

int32_t FUN_142915670(CoverageMap_142915670* map, int32_t value)
{
    if (value == map->cachedValue)
        return map->results[map->count].index;

    CoverageData_142915670* data = map->inner->data;
    int32_t total = static_cast<int32_t>(data->count);
    uint32_t found = 0;
    CoverageTable_142915670* table = data->table;
    int32_t product = total * value;
    map->count = 0;
    int32_t wordIndex = product >> 5;
    product &= 0x1f;
    int32_t remaining = total;
    int32_t resultIndex = static_cast<int32_t>(found) + 1;
    map->cachedValue = value;
    int64_t wordCursor = static_cast<int64_t>(wordIndex);

    uint16_t highMask;
    uint16_t lowMask;

    if (total == 0)
        goto finish;

    highMask = 0x7fff;
    lowMask = 0x3fff;

    while (true)
    {
        int64_t currentWord = wordCursor;
        int32_t bitsAvail = 32 - product;
        ++wordCursor;
        int32_t stride = table->stride;
        int32_t* chosen = (bitsAvail <= remaining) ? &bitsAvail : &remaining;
        int32_t shift = product;
        int32_t bitCount = *chosen;
        uint8_t* bits = table->bits;
        int64_t offset = stride * currentWord;
        uint32_t word = *reinterpret_cast<uint32_t*>(bits + offset);
        remaining -= bitCount;
        word >>= shift;

        if (bitCount != 0)
        {
            do
            {
                --bitCount;
                uint16_t* output = map->output;
                uint32_t bit = word;
                int64_t index = resultIndex;
                bit &= 1;
                uint16_t* slot = &output[index];

                if (found != 0)
                {
                    if ((*slot & highMask) == 0)
                    {
                        map->results[map->count].index = static_cast<uint16_t>(resultIndex);
                        ++map->count;
                    }
                    uint16_t masked = static_cast<uint16_t>(*slot & lowMask);
                    ++masked;
                    resultIndex = static_cast<int32_t>(masked) - static_cast<int32_t>(bit);
                }
                found |= bit;
                word >>= 1;
            } while (bitCount != 0);
        }

        product = 0;
        if (remaining == 0)
            break;
    }

finish:
    map->results[map->count].index = static_cast<uint16_t>(resultIndex);
    return resultIndex;
}
}   // namespace f4m_142915670
