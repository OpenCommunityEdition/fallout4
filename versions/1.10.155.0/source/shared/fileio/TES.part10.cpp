#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1401040b0
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> > >   tesobjectcell.h:780
namespace f4m_1401040c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker_1401040c0
{
    Locker_1401040c0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~Locker_1401040c0()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item_1401040c0;
struct Visitor_1401040c0;

uint32_t TES_FilterRefsByRadius_op_call(Visitor_1401040c0* visitor, Item_1401040c0* item) throw(); // 1 to continue

struct Owner_1401040c0
{
    uint32_t TESObjectCELL_ForEachReference(Visitor_1401040c0* visitor);

    uint8_t          unk00[0x70];
    Item_1401040c0** items; // 0x70
    uint64_t         unk78;
    uint32_t         count; // 0x80
    uint8_t          unk84[0x3C];
    BSSpinLock       lock;  // 0xC0
};

// Visits the items from last to first under the lock until the visitor stops; returns its last answer.
uint32_t Owner_1401040c0::TESObjectCELL_ForEachReference(Visitor_1401040c0* visitor)
{
    Locker_1401040c0 locker(&lock);
    uint32_t result = 1;
    for (int64_t i = static_cast<int32_t>(count - 1); i >= 0 && result == 1; --i)
    {
        Item_1401040c0* item = items[i];
        result = TES_FilterRefsByRadius_op_call(visitor, item);
    }
    return result;
}
}   // namespace f4m_1401040c0

// @f4 0x140104260
// TESObjectCELL::ForEachReference<`anonymous namespace'::SetCullMarkersFunctor>   tesobjectcell.h:798
namespace f4m_140104270 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int SetCullMarkersFunctor_op_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference_2(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = SetCullMarkersFunctor_op_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140104270

// @f4 0x140104710
// MemoryLevelManager::OnMemoryFree<<lambda_089a2d41720dd5713f93e4b39fcd751b> >   memorylevelmanager.h:35
namespace f4m_140104720 {
extern "C" {
void MemoryLevelManager_BeginMemoryFree(void* context, uint64_t* state, uint32_t index, bool enabled);
void lambda_089a2d41_op_call(void* object);
void MemoryLevelManager_FreeReleasedObjects(void* context);
void MemoryLevelManager_EndMemoryFree(void* context, uint64_t* state);
}

// src: reasoned name from the paired calls that save and restore context state.
void ProcessObjectWithSavedContext(void* context, void* object)
{
    uint64_t state;
    MemoryLevelManager_BeginMemoryFree(context, &state, 0, true);
    lambda_089a2d41_op_call(object);
    MemoryLevelManager_FreeReleasedObjects(context);
    MemoryLevelManager_EndMemoryFree(context, &state);
}
}   // namespace f4m_140104720

// @f4 0x140104760
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:547
namespace f4m_140104770 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140104770

// @f4 0x1401048a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:547
namespace f4m_1401048b0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1401048b0
