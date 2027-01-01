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

// @f4 0x140104460
// IsInArray<BSTEventSink<CellAttachDetachEvent> *,ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *,BSTEventSink<CellAttachDetachEvent> *>,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent>   bstarrayalg.h:305
namespace f4m_140104470 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent>*, BSTEventSink<CellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkCellAttachDetachEvent* a, const BSTEventSinkCellAttachDetachEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key, BSTEventSinkCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104470

// @f4 0x1401044c0
// IsInArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent> *>   bstarrayalg.h:310
namespace f4m_1401044d0 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401044d0

// @f4 0x140104520
// IsInArray<BSTEventSink<LoadingStatusChanged::Event> *,ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *,BSTEventSink<LoadingStatusChanged::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Load   bstarrayalg.h:305
namespace f4m_140104530 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event>*, BSTEventSink<LoadingStatusChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkLoadingStatusChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkLoadingStatusChanged_Event* a, const BSTEventSinkLoadingStatusChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkLoadingStatusChanged_EventPtrArray& array, BSTEventSinkLoadingStatusChanged_Event*& key, BSTEventSinkLoadingStatusChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLoadingStatusChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104530

// @f4 0x140104580
// IsInArray<BSTEventSink<LoadingStatusChanged::Event> *,BSTArrayHeapAllocator,BSTEventSink<LoadingStatusChanged::Event> *>   bstarrayalg.h:310
namespace f4m_140104590 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkLoadingStatusChanged_EventPtrArray& array, BSTEventSinkLoadingStatusChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLoadingStatusChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104590

// @f4 0x1401045e0
// IsInArray<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:305
namespace f4m_1401045f0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectCELL*, TESObjectCELL*>: tells whether two items are the same.
struct TESObjectCELLEqualFunctor {
    bool operator()(const TESObjectCELL* a, const TESObjectCELL* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_5(TESObjectCELLPtrArray& array, TESObjectCELL*& key, TESObjectCELLEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectCELL**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401045f0

// @f4 0x140104640
// IsInArray<TESObjectCELL *,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:310
namespace f4m_140104650 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_6(TESObjectCELLPtrArray& array, TESObjectCELL*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectCELL**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104650

// @f4 0x1401046a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:45
namespace f4m_1401046b0 {
uint8_t* BSTIntrusiveRBTree_Iterate(uint8_t* node)
{
    uint8_t* res = nullptr;
    if (node) {
        uint8_t* left = *reinterpret_cast<uint8_t**>(node + 0x18);
        if (left) {
            uint8_t* r = *reinterpret_cast<uint8_t**>(left + 0x10);
            if (r) {
                do {
                    node = r;
                    r = *reinterpret_cast<uint8_t**>(r + 0x10);
                } while (r);
                return node;
            }
            return left;
        }
        uint8_t* parent = reinterpret_cast<uint8_t*>(*reinterpret_cast<uintptr_t*>(node + 0x28) & ~static_cast<uintptr_t>(1));
        while (parent && !res) {
            if (*reinterpret_cast<uint8_t**>(parent + 0x10) == node) {
                res = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<uint8_t*>(*reinterpret_cast<uintptr_t*>(parent + 0x28) & ~static_cast<uintptr_t>(1));
            }
        }
    }
    return res;
}
}   // namespace f4m_1401046b0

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

// @f4 0x1401049e0
// RemoveFirstEqualFast<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:454
namespace f4m_1401049f0 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_f(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401049f0

// @f4 0x140104a80
// RemoveFirstEqualFast<TESObjectCELL *,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:462
namespace f4m_140104a90 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_2(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140104a90

// @f4 0x140104b20
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:491
namespace f4m_140104b30 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140104b30

// @f4 0x140104c70
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:491
namespace f4m_140104c80 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140104c80

// @f4 0x140104dc0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:436
namespace f4m_140104dd0 {
struct TaggedTreeNode140104dd0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode140104dd0* left;
    TaggedTreeNode140104dd0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_140104dd0(TaggedTreeNode140104dd0*& root, TaggedTreeNode140104dd0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode140104dd0* pivot = node->right;
    TaggedTreeNode140104dd0* parent = reinterpret_cast<TaggedTreeNode140104dd0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode140104dd0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_140104dd0

// @f4 0x140104e30
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:436
namespace f4m_140104e40 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_140104e40
