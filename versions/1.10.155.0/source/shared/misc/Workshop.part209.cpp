#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x14022a770
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectAre   bstbtree.h:966
namespace f4m_14022a780 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace f4m_14022a780

// @f4 0x14022ac10
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObject   bstbtree.h:251
namespace f4m_14022ac20 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_14022ac20
