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

// @f4 0x1426f1d60
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned _   bstbtree.h:251
namespace f4m_1426f1d70 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1426f1d70

// @f4 0x1426f1d80
// BSTBTree<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObje   bstbtree.h:1212
namespace f4m_1426f1d90 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1426f1d90

// @f4 0x1426f1dd0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::E   bstbtree.h:212
namespace f4m_1426f1de0 {
// One block handed out by the allocator.
struct PooledBlock1426f1de0 {
    uint8_t unk00[0x30];
    void* next;     // 30
    uint8_t unk38[0x30];
    uint32_t count; // 68
};

// An allocator that keeps a current block.
struct BlockAllocator1426f1de0 {
    uint64_t lock;                 // 00
    uint32_t used;                 // 08
    uint32_t state;                // 0c
    PooledBlock1426f1de0* current; // 10
    void* freeList;                // 18
};

void BSTObjectArenaScrapAllocBase_ctor(BlockAllocator1426f1de0* allocator);
PooledBlock1426f1de0* BSTObjectArenaScrapAlloc_Allocate(BlockAllocator1426f1de0* allocator, uint32_t size);

// Constructor: initializes the allocator and takes its first block; its name is not known yet.
BlockAllocator1426f1de0* BSTBTreePolicy_ctor(BlockAllocator1426f1de0* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->state = 6;
    allocator->used = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock1426f1de0* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->count = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace f4m_1426f1de0

// @f4 0x1426f1e20
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,unsigned __int64,BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapB   bsthashmap.h:151
namespace f4m_1426f1e30 {
struct BTreeNode;

// A node pool for a six-slot search tree.
struct BTree {
    void* memory;             // 0x00
    uint32_t count;           // 0x08
    uint32_t slots;           // 0x0C
    BTreeNode* root;          // 0x10
    BTreeNode* freeList;      // 0x18
};

// One tree node: six keys, six child links, its parent and its count.
struct BTreeNode {
    uint64_t keys[6];         // 0x00
    BTreeNode* children[6];   // 0x30
    BTreeNode* parent;        // 0x60
    uint32_t count;           // 0x68
    uint32_t flags;           // 0x6C
    uint64_t unk70;           // 0x70
    uint64_t unk78;           // 0x78
};

void BSTObjectArenaScrapAllocBase_ctor(BTree* self);
void* BSTObjectArenaScrapAlloc_Allocate(BTree* self, uint32_t bytes);

BTree* BSTHashMapBase_ctor(BTree* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->slots = 6;
    self->count = 0;
    self->root = 0;
    self->freeList = 0;
    BTreeNode* node = (BTreeNode*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    node->count = 0;
    node->children[0] = 0;
    self->root = node;
    return self;
}
}   // namespace f4m_1426f1e30

// @f4 0x1426f1e70
// BSTScrapSet<unsigned __int64>::BSTScrapSet<unsigned __int64>   bstscrapset.h:48
namespace f4m_1426f1e80 {
struct ScratchHeap;
struct WorkBlock
{
    void*& Next()
    {
        const size_t nextOffset = 0x30;
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& Used()
    {
        const size_t usedOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + usedOffset);
    }
};

struct WorkPool
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t blockCapacity;
    WorkBlock* first;
    WorkBlock* last;
};

WorkPool* BSTObjectArenaScrapAllocBase_ctor(WorkPool* pool);
WorkBlock* BSTObjectArenaScrapAlloc_Allocate(WorkPool* pool, uint32_t bytes);

WorkPool* BSTScrapSet_ctor(WorkPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 6;
    pool->size = 0;
    pool->first = 0;
    pool->last = 0;
    WorkBlock* first = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    first->Used() = 0;
    first->Next() = 0;
    pool->first = first;
    return pool;
}
}   // namespace f4m_1426f1e80

// @f4 0x1426f20d0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::   bstbtree.h:237
namespace f4m_1426f20e0 {
struct Node_1426f20e0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1426f20e0* next;
    };
    uint32_t count;
};

struct Tree_1426f20e0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1426f20e0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1426f20e0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1426f20e0* self);

struct Tree_1426f20e0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1426f20e0* root;
    Node_1426f20e0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1426f20e0::BSTBTreePolicy_dtor() {
    Node_1426f20e0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1426f20e0* cur = freeList; cur != nullptr; ) {
        Node_1426f20e0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1426f20e0

// @f4 0x1426f2820
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1426f2830 {
struct PooledTreeNode {
    uint64_t keys[6];
    PooledTreeNode* children[7];
    uint32_t keyCount;
};

struct PooledSearchTree {
    void* allocatorState;
    uint32_t size;
    uint32_t capacity;
    PooledTreeNode* root;
    PooledTreeNode* freeNodes;

    void Clear(bool releaseCachedNodes);
};

extern void BSTBTreePolicy_ClearNode(PooledSearchTree* tree, PooledTreeNode** root,
                         uint32_t* scratch, bool releaseNodes);
extern void BSTObjectArenaScrapAlloc_Deallocate(PooledSearchTree* tree, PooledTreeNode* node);

// src: reasoned name from recursive tree clearing and cached-node release.
void PooledSearchTree::Clear(bool releaseCachedNodes) {
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(this, &root, &scratch, releaseCachedNodes);
    if (releaseCachedNodes) {
        PooledTreeNode* node = freeNodes;
        while (node) {
            PooledTreeNode* removed = node;
            node = node->children[0];
            BSTObjectArenaScrapAlloc_Deallocate(this, removed);
        }
    }
    size = 0;
}
}   // namespace f4m_1426f2830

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
