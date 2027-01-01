#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <functional>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426f2e60
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_1426f2e70 {
struct BTreeNode_1426f2e70
{
    uint64_t keys[6];
    BTreeNode_1426f2e70* children[7];
    uint32_t count;
};

struct BTreeSet_1426f2e70
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_1426f2e70* root;
};
bool BSTBTreePolicy_QContainsKeyImpl(BTreeSet_1426f2e70* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_1426f2e70* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1426f2e70
