#include "f4_common.h"
#include <intrin.h>
#include <string.h>


// 1.10.163: 0x1428e20f0
namespace f4m_1428e20f0 {
// Clears the bits in [first, last) of a packed bit array.
void FUN_1428e20f0(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
}   // namespace f4m_1428e20f0

// 1.10.163: 0x1428e2190
namespace f4m_1428e2190 {
static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

struct RankDirectory {
    unsigned* table;
    unsigned count;

    unsigned largeCount() const { return count >> 16; }
    unsigned mediumCount() const { return (count >> 8) - largeCount(); }
    unsigned smallCount() const { return (count >> 4) - (count >> 8); }
    unsigned mediumWords() const { return (mediumCount() + 1) >> 1; }
    unsigned smallWords() const { return (smallCount() + 3) >> 2; }
    void FUN_1428e2190(const unsigned* input);
};

void RankDirectory::FUN_1428e2190(const unsigned* input) {
    if (!count) return;
    unsigned words = static_cast<int>(2 * count + 31) >> 5;
    int large = 0;
    int medium = 0;
    int small = 0;
    unsigned largeBase = 0;
    unsigned mediumBase = 0;
    unsigned total = 16 - leafCount(input[0]);
    memset(table, 0, sizeof(unsigned) * (largeCount() + mediumWords() + smallWords()));
    for (unsigned word = 1; word < words; ++word) {
        if (!(word & 4095)) {
            table[large++] = total;
            largeBase = total;
            mediumBase = total;
        } else if (!(word & 15)) {
            unsigned offset = static_cast<unsigned short>(total - largeBase);
            mediumBase = total;
            int shift = (medium & 1) * 16;
            unsigned& destination = table[static_cast<int>(largeCount()) + (medium >> 1)];
            destination |= ((offset & 255) << shift) | ((offset >> 8) << (shift + 8));
            ++medium;
        } else {
            unsigned offset = static_cast<unsigned char>(total - mediumBase);
            table[static_cast<int>(largeCount() + mediumWords()) + (small >> 2)] |= offset << ((small & 3) * 8);
            ++small;
        }
        total += 16 - leafCount(input[word]);
    }
}
}   // namespace f4m_1428e2190

// 1.10.163: 0x1428e28f0
namespace f4m_1428e28f0 {
namespace Umbra
{
class KDTree
{
 public:
    static int getLUTSize(int numNodes);
};

// src: PDB 1.10.155 0x1428e28f0 (Umbra::KDTree::getLUTSize)
int KDTree::getLUTSize(int numNodes)
{
    unsigned int n = (unsigned int)numNodes;
    unsigned int level16 = n >> 16;
    unsigned int level8 = n >> 8;
    unsigned int level4 = n >> 4;
    return (int)((level16 + ((level8 - level16 + 1) >> 1) + ((level4 - level8 + 3) >> 2)) * sizeof(unsigned int));
}
}
}   // namespace f4m_1428e28f0
