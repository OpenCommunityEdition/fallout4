#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1402298e0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_e48c2df   bstbtree.h:1018
namespace f4m_1402298f0 {
int lambda_e48c2df3_op_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_7(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_7(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_e48c2df3_op_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_7(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_1402298f0
