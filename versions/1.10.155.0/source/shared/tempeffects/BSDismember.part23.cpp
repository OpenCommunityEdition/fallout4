#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1402ba1d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<Ni   bstbtree.h:507
namespace f4m_1402ba1e0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba1e0
