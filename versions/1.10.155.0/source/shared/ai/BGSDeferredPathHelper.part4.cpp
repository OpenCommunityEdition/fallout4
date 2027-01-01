#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x14000c7b0
// BGSDeferredPathHelper::CheckAndSetDeferredPath   bgsdeferredpathhelper.cpp:54
namespace f4m_14000c7b0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct OwnedObject;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

struct Ref_14000c7b0 {
    virtual void unk00(uint32_t flags);
    uint32_t unk08;
};

struct Req_14000c7b0 {
    uint32_t unk00;
};

struct Res_14000c7b0 {
    uint32_t unk00;
    uint32_t unk04;
    Ref_14000c7b0* unk08;
    Req_14000c7b0* request;
};

struct Own_14000c7b0 {
    void* unk00;
    Ref_14000c7b0* shared;
    uint8_t active;
};

void BSActorPathingMessage_ctor(Res_14000c7b0* result);
bool BSActorPathingMessageQueue_TryPop(void* source, Res_14000c7b0* result);
void Actor_SetPathfindingRequestAndPath(void* target, Ref_14000c7b0** slot, Req_14000c7b0** request, bool flag);

static inline void ReleaseRef_14000c7b0(Ref_14000c7b0* ref)
{
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&ref->unk08)) == 0)
        ref->unk00(1);
}

bool BGSDeferredPathHelper_CheckAndSetDeferredPath(Own_14000c7b0* owner, void* target)
{
    bool changed = false;

    if (owner->active)
    {
        Res_14000c7b0 res;
        BSActorPathingMessage_ctor(&res);

        if (BSActorPathingMessageQueue_TryPop(owner->unk00, &res))
        {
            if (res.unk00 == 0 && res.unk08 == owner->shared)
            {
                Actor_SetPathfindingRequestAndPath(target, &owner->shared, &res.request, true);

                Ref_14000c7b0* old = owner->shared;
                if (old != nullptr)
                {
                    owner->shared = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&old->unk08)) == 0)
                        old->unk00(1);
                }
                owner->active = 0;
                changed = true;
            }
        }

        Req_14000c7b0* req = res.request;
        if (req != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&req->unk00)) == 0)
        {
            BSPathingSolution_dtor(req);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate((void*)&DAT_1438cc980, (void*)(reinterpret_cast<OwnedObject*>(req)), 0);
        }

        ReleaseRef_14000c7b0(res.unk08);
    }

    return changed;
}
}   // namespace f4m_14000c7b0

// @f4 0x14000c8f0
// BGSDeferredPathHelper::CheckAndReturnDeferredPath   bgsdeferredpathhelper.cpp:77
namespace f4m_14000c8f0 {
struct Res_14000c7b0;

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct OwnedObject;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

class Shared_14000c8f0 {
public:
    virtual void Unk00(uint32_t flags);

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;
};

struct Request_14000c8f0 {
    uint32_t unk00;
};

struct Result_14000c8f0 {
    uint32_t unk00;
    uint32_t unk04;
    Shared_14000c8f0* unk08;
    Request_14000c8f0* unk10;
};

struct Holder_14000c8f0 {
    void* unk00;
    Shared_14000c8f0* shared;
    uint8_t active;
};
void BSActorPathingMessage_ctor(Res_14000c7b0*);
bool BSActorPathingMessageQueue_TryPop(void*,Res_14000c7b0*);
void BSTSmartPointer_op_assign(void* argument, Request_14000c8f0** request);

bool BGSDeferredPathHelper_CheckAndReturnDeferredPath(Holder_14000c8f0* holder, void* argument)
{
    bool changed = holder->active == 0;
    if (holder->active)
    {
        Result_14000c8f0 result;
        BSActorPathingMessage_ctor((Res_14000c7b0*)&result);
        if (BSActorPathingMessageQueue_TryPop(holder->unk00, (Res_14000c7b0*)&result) && result.unk00 == 0 && result.unk08 == holder->shared)
        {
            BSTSmartPointer_op_assign(argument, &result.unk10);

            Shared_14000c8f0* shared = holder->shared;
            if (shared)
            {
                holder->shared = 0;
                if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                    shared->Unk00(1);
            }
            holder->active = 0;
            changed = true;
        }

        Request_14000c8f0* request = result.unk10;
        if (request)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&request->unk00)) == 0)
            {
                BSPathingSolution_dtor(request);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate((void*)&DAT_1438cc980, (void*)(reinterpret_cast<OwnedObject*>(request)), 0);
            }
        }

        Shared_14000c8f0* shared = result.unk08;
        if (shared)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                shared->Unk00(1);
        }
    }
    return changed;
}
}   // namespace f4m_14000c8f0

// @f4 0x14000ccf0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:547
namespace f4m_14000ccf0 {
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
}   // namespace f4m_14000ccf0

// @f4 0x14000ce30
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:547
namespace f4m_14000ce30 {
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
}   // namespace f4m_14000ce30

// @f4 0x14000d3a0
// BSActorPathingMessageQueue::BSActorPathingMessageQueue   bspathmanager.h:110
namespace f4m_14000d3a0 {
// addr: 0x14000d3a0
// src: reasoned name

union U14000d3a0
{
    struct { volatile int32_t c; volatile int32_t d; } pair;
    volatile uint64_t q;
};

struct S14000d3a0
{
    volatile int32_t a;                // +0x00
    char pad0[4];
    int32_t b;                 // +0x08
    char pad1[0x1c];
    char sub[8];               // +0x28
    U14000d3a0 u;              // +0x30
};

extern "C" void BSTArrayBase_ctor(void*);

S14000d3a0* BSActorPathingMessageQueue_ctor(S14000d3a0* self)
{
    self->a = 0;
    self->b = 0x80000000;
    BSTArrayBase_ctor(&self->sub);
    self->u.pair.c = 0;
    self->u.pair.d = 0;
    self->u.q;
    return self;
}
}   // namespace f4m_14000d3a0

// @f4 0x14000e820
// BSPathManager::QInstance   bspathmanager.h:260
namespace f4m_14000e820 {
extern uint32_t DAT_1458cd0c8;
extern char DAT_1458cd0a8;
extern char QInstance_2_destroy_instance;
void BSPathManager_ctor(void*);
void atexit_f(void*);
char* BSPathManager_QInstance()
{
    char* p = &DAT_1458cd0a8;
    uint32_t v = DAT_1458cd0c8;
    if (!(v & 1)) {
        DAT_1458cd0c8 = v | 1;
        BSPathManager_ctor(p);
        atexit_f(&QInstance_2_destroy_instance);
    }
    return p;
}
}   // namespace f4m_14000e820

// @f4 0x1429a0000
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a0010 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429a0010

// @f4 0x1429a0030
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a0040 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a0040

// @f4 0x142b517b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b517c0 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b517c0

// @f4 0x142b51840
// `BSPathManager::QInstance'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142b51850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd0a8;
void BSPathManager_dtor(void *object);

void QInstance_2_destroy_instance_2() { BSPathManager_dtor(&DAT_1458cd0a8); }
}   // namespace f4m_142b51850
