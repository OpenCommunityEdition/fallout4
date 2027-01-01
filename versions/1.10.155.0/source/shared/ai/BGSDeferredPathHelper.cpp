#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x14000c490
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14000c490 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14000c490

// @f4 0x14000c4b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14000c4b0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14000c4b0

// @f4 0x14000c4f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14000c4f0 {
// Copies a 32-bit value into the destination and returns the destination.
uint32_t* lambda_3917b636_ctor(uint32_t* dest, const uint32_t* src)
{
    *dest = *src;
    return dest;
}
}   // namespace f4m_14000c4f0

// @f4 0x14000c500
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000c500 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c500

// @f4 0x14000c550
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000c550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c550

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

// @f4 0x14000ca30
// <lambda_1414d02390418b37fc808ae1d6e0c191>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000ca30 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1414d023_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000ca30

// @f4 0x14000cab0
// <lambda_4bc94722c341f4b6f80f10b9b62a76bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000cab0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4bc94722_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000cab0

// @f4 0x14000cb40
// <lambda_30a44fcfbeac40cbe6a460794a9362e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000cb40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_30a44fcf_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000cb40

// @f4 0x14000cb60
// <lambda_30a44fcfbeac40cbe6a460794a9362e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000cb60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_30a44fcf(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000cb60

// @f4 0x14000cbb0
// <lambda_96d1c8de812d896f7ffa912eb081ad36>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000cbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96d1c8de_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000cbb0

// @f4 0x14000cc00
// <lambda_96d1c8de812d896f7ffa912eb081ad36>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000cc00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96d1c8de(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000cc00

// @f4 0x14000cc80
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:45
namespace f4m_14000cc80 {
struct NodeCC {
    void* pad0;
    void* pad8;
    NodeCC* p10;
    NodeCC* p18;
    void* pad20;
    size_t p28;
};

NodeCC* BSTIntrusiveRBTree_Iterate(NodeCC* self)
{
    NodeCC* result = nullptr;
    if (self) {
        NodeCC* c = self->p18;
        if (c) {
            NodeCC* n = c->p10;
            if (n) {
                for (;;) {
                    self = n;
                    n = n->p10;
                    if (!n)
                        break;
                }
                return self;
            }
            return c;
        }

        NodeCC* prev = self;
        NodeCC* p = (NodeCC*)(self->p28 & ~(size_t)1);
        while (p) {
            if (result)
                break;
            if (p->p10 == prev)
                result = p;
            else {
                prev = p;
                p = (NodeCC*)(p->p28 & ~(size_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_14000cc80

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

// @f4 0x14000cf70
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:491
namespace f4m_14000cf70 {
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
}   // namespace f4m_14000cf70

// @f4 0x14000d0c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:491
namespace f4m_14000d0c0 {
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
}   // namespace f4m_14000d0c0

// @f4 0x14000d210
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:436
namespace f4m_14000d210 {
struct NodeD {
    void* pad0;
    void* pad8;
    NodeD* p10;
    NodeD* p18;
    void* pad20;
    size_t link;
};

void BSTIntrusiveRBTree_Rotate_2(NodeD** out, NodeD* node)
{
    NodeD* a = node->p18;
    size_t link = node->link;
    NodeD* parent = a->p10;

    a->p10 = node;
    node->link = (node->link & 1) | (size_t)a;
    link &= ~(size_t)1;
    node->p18 = parent;

    if (parent)
        parent->link = (parent->link & 1) | (size_t)node;

    if (!link)
        *out = a;
    else if (((NodeD*)link)->p10 == node)
        ((NodeD*)link)->p10 = a;
    else
        ((NodeD*)link)->p18 = a;

    a->link = (a->link & 1) | link;
}
}   // namespace f4m_14000d210

// @f4 0x14000d280
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:436
namespace f4m_14000d280 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->left;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->right;

    replacement->right = pivot;
    pivot->SetParent(replacement);
    pivot->left = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->right == pivot)
        parent->right = replacement;
    else
        parent->left = replacement;

    replacement->SetParent(parent);
}
}   // namespace f4m_14000d280

// @f4 0x14000d2f0
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSReso   type_traits:1790
namespace f4m_14000d2f0 {
void* std_move(void* value)
{
    return value;
}
}   // namespace f4m_14000d2f0

// @f4 0x14000d300
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_14000d300 {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTArray_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace f4m_14000d300

// @f4 0x14000d330
// BSTSmallArray<BSActorPathingMessage,1>::BSTSmallArray<BSActorPathingMessage,1>   bstsmallarray.inl:129
namespace f4m_14000d330 {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTSmallArray_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace f4m_14000d330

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

// @f4 0x14000d400
// BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_14000d400 {
extern "C" void BSFixedString_ctor(void*);

struct S {
    uint64_t f0;
    uint8_t flag8;
    char pad9[7];
    uintptr_t obj10;
};

S* EntryDBTraits_CArgs_ctor(S* self)
{
    memset(self, 0, 8);
    uint32_t f = *(uint32_t*)((char*)self + 8);
    self->flag8 = (uint8_t)((f & 0xed) | 0x2d);
    BSFixedString_ctor(&self->obj10);
    return self;
}
}   // namespace f4m_14000d400

// @f4 0x14000d480
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::~BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_14000d480 {
struct ArrayStorage {
    uint32_t capacityAndFlags;
    union {
        void* heapData;
        uint8_t inlineData[24];
    };
    BSTArrayBase base;
};

extern "C" {
void BSTArray_DestructItems(ArrayStorage* self, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ArrayStorage* self);
void BSTArrayBase_dtor(BSTArrayBase* base);
}

void FUN_14000df10_cleanup(ArrayStorage* self);

void FUN_14000df10_cleanup(ArrayStorage* self)
{
    if ((self->capacityAndFlags & 0x80000000u)
            ? static_cast<void*>(self->inlineData)
            : self->heapData) {
        BSTArray_DestructItems(self, 0, self->base.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->base.size = 0;
    }

    BSTArrayBase_dtor(&self->base);
}
}   // namespace f4m_14000d480

// @f4 0x14000d4d0
// BSTSmallArray<BSActorPathingMessage,1>::~BSTSmallArray<BSActorPathingMessage,1>
namespace f4m_14000d4d0 {
extern "C" void BSTArray_DestructItems(void* self, uint32_t a, uint32_t b);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls_14000d4d0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x10];
    uint32_t unk20;
};

extern "C" void BSTSmallArray_dtor(Cls_14000d4d0* self)
{
    void* rax;
    if (self->flags & 0x80000000U) {
        rax = &self->data;
    } else {
        rax = self->data;
    }
    if (rax != nullptr) {
        BSTArray_DestructItems(self, 0, self->unk20);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
}
}   // namespace f4m_14000d4d0

// @f4 0x14000d540
// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14000d540 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct S { long* ptr; };

void BSTSmartPointer_dtor(S* self)
{
    long* rc = self->ptr;
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, rc, 0);
    }
}
}   // namespace f4m_14000d540

// @f4 0x14000d5a0
// BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> >:   bsresourceentrydb.h:351
namespace f4m_14000d5a0 {
class NiNode;
template <class T> class NiPointer { public: T* m_pObject; };
namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> NodeEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<NodeEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

// src: PC_PDB_2019 0x14000d5a0
template <>
BSResource::RHandleType<NodeEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::~RHandleType() {
    NodeEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace f4m_14000d5a0

// @f4 0x14000d610
// BSActorPathingMessage::~BSActorPathingMessage
namespace f4m_14000d610 {
extern "C" long _InterlockedDecrement(volatile long* value);

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

struct CountedAtZero {
    volatile long refCount;
};

struct CountedVtable {
    void (*destructor)(void* object, int mode);
};

struct CountedAtEight {
    CountedVtable* vtable;
    volatile long refCount;
};

struct Holder {
    void* field0;
    CountedAtEight* object;
    CountedAtZero* counted;
};

void BSActorPathingMessage_dtor(Holder* holder)
{
    CountedAtZero* counted = holder->counted;
    if (counted && !_InterlockedDecrement(&counted->refCount)) {
        BSPathingSolution_dtor(counted);
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, counted, false);
    }

    CountedAtEight* object = holder->object;
    if (object && !_InterlockedDecrement(&object->refCount))
        object->vtable->destructor(object, 1);
}
}   // namespace f4m_14000d610

// @f4 0x14000d690
// BSActorPathingMessageQueue::~BSActorPathingMessageQueue
namespace f4m_14000d690 {
struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[3];
    };
    BSTArrayBase count;
};

struct SmallArrayOwner
{
    uint64_t header;
    SmallArrayStorage storage;
};

extern "C" {
void BSTArray_DestructItems(SmallArrayStorage* storage, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
}

// src: Fallout 4 1.10.163 small-array cleanup routine.
void DestroySmallArrayStorage(SmallArrayOwner* self)
{
    SmallArrayStorage* storage = &self->storage;
    void* data = (storage->capacityAndFlags & 0x80000000u)
        ? storage->inlineData
        : storage->heapData;

    if (data)
    {
        BSTArray_DestructItems(storage, 0, storage->count.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(storage);
        storage->count.size = 0;
    }

    BSTArrayBase_dtor(&storage->count);
}
}   // namespace f4m_14000d690

// @f4 0x14000d6e0
// BSIntrusiveRefCounted::~BSIntrusiveRefCounted   bstsmartpointer.h:579
namespace f4m_14000d6e0 {
// Does nothing (an empty override or callback).
void BSIntrusiveRefCounted_dtor()
{
}
}   // namespace f4m_14000d6e0

// @f4 0x14000d700
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::Entr   bsresourcestreamer.h:48
namespace f4m_14000d700 {
// Does nothing (an empty override or callback).
void StreamerTraits_StreamRequest_dtor()
{
}
}   // namespace f4m_14000d700

// @f4 0x14000d710
// BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14000d710 {
void BSActorPathingMessageQueue_scalar_deleting_destructor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_op_assign_2(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_destructor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14000d710

// @f4 0x14000d750
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14000d750 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign_3(RefPointerSlot* target, RefPointerSlot* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace f4m_14000d750

// @f4 0x14000d790
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14000d790 {
struct RefCounted
{
    virtual void unknown000(int mode) = 0;
    long refCount;
};

struct PointerHolder
{
    RefCounted* value;
};

PointerHolder* BSTSmartPointer_op_assign_4(PointerHolder* holder, RefCounted* newValue)
{
    RefCounted* oldValue = holder->value;
    if (newValue != oldValue)
    {
        if (newValue != NULL)
            _InterlockedIncrement(&newValue->refCount);
        holder->value = newValue;
        if (oldValue != NULL && _InterlockedDecrement(&oldValue->refCount) == 0)
            oldValue->unknown000(1);
    }
    return holder;
}
}   // namespace f4m_14000d790

// @f4 0x14000d7d0
// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14000d7d0 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct Ref { long count; };
struct S { Ref* ptr; };

S* BSTSmartPointer_op_assign(S* self, Ref** src)
{
    Ref* nu = *src;
    Ref* old = self->ptr;
    if (nu != old) {
        if (nu) _InterlockedIncrement(&nu->count);
        self->ptr = nu;
        if (old) {
            if (_InterlockedDecrement(&old->count) == 0) {
                BSPathingSolution_dtor(old);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, old, 0);
            }
        }
    }
    return self;
}
}   // namespace f4m_14000d7d0

// @f4 0x14000d8c0
// BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_14000d8c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void BSFixedString_op_assign(void*, void*);

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;

        ArgsType(const ArgsType& other)
            : eLODFadeMult(other.eLODFadeMult)
            , uiLoadLevel(other.uiLoadLevel)
            , bPrepareAfterLoad(other.bPrepareAfterLoad)
            , bFaceGenModel(other.bFaceGenModel)
            , bUseErrorMarker(other.bUseErrorMarker)
            , bPerformProcess(other.bPerformProcess)
            , bCreateFadeNode(other.bCreateFadeNode)
            , bLoadTextures(other.bLoadTextures)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB
{
};

template <class TDBTraits, class TEntryDB>
class EntryDBTraits
{
public:
    struct CArgs_14000d8c0
    {
        CArgs_14000d8c0(const CArgs_14000d8c0& arRhs);

        BSModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
}

// src: PC_PDB_2019 0x14000d8c0
BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs_14000d8c0::CArgs_14000d8c0(const CArgs_14000d8c0& arRhs)
    : UserArgs(arRhs.UserArgs)
{
    BSFixedString_op_assign(&NameText, (void*)&arRhs.NameText);
}
}   // namespace f4m_14000d8c0

// @f4 0x14000d9d0
// BSActorPathingMessage::`scalar deleting destructor'
namespace f4m_14000d9d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSActorPathingMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSActorPathingMessage_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSActorPathingMessage_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000d9d0

// @f4 0x14000da30
// BSActorPathingMessageQueue::`scalar deleting destructor'
namespace f4m_14000da30 {
// src: PC_PDB_2019 0x14000da30
// Shared/AI/BGSDeferredPathHelper.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

class NiRefObject;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// Only the layout is needed here (the destructor is called out of line).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Reasoned from its constructor, destructor and operator= (0x1424a4430, 0x14000d610, 0x1424a44d0); member names are not known.
class BSActorPathingMessage
{
public:
    ~BSActorPathingMessage();

    unsigned int uiType;                                                         // 0xFFFFFFFF when constructed
    NiPointer<NiRefObject> spObject;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSActorPathingMessage, 1> MessagesA;
    BSSpinLock MessagesALock;
};

// BSActorPathingMessageQueue::`scalar deleting destructor'
void* BSActorPathingMessageQueue_scalar_deleting_destructor(BSActorPathingMessageQueue* p, unsigned int uiFlags)
{
    p->BSActorPathingMessageQueue::~BSActorPathingMessageQueue();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_14000da30

// @f4 0x14000dad0
// BSPathingSolution::`scalar deleting destructor'
namespace f4m_14000dad0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPathingSolution_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSPathingSolution_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000dad0

// @f4 0x14000db30
// BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_14000db30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14000db30

// @f4 0x14000dbd0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:365
namespace f4m_14000dbd0 {
extern "C" void EntryDBTraits_CArgs_op_assign(void* context, void* entry);

void* FUN_14000d8c0_owner(void* base, void* slot, void* context); // src: slot release

void* FUN_14000d8c0_owner(void* base, void* slot, void* context)
{
    void*& value = *reinterpret_cast<void**>(static_cast<char*>(slot) + 0x38);
    void* result = value;
    const uint32_t index = static_cast<uint32_t>(
        (static_cast<char*>(slot) - static_cast<char*>(base) - 0x10000) >> 6);
    EntryDBTraits_CArgs_op_assign(context, static_cast<char*>(base) +
        (static_cast<size_t>(index) * 3 + 0xe080) * 8);
    value = 0;
    return result;
}
}   // namespace f4m_14000dbd0

// @f4 0x14000dc20
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::D   bstlocklessqueue.h:218
namespace f4m_14000dc20 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {
struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    StreamRequest** ppRoot;
    uint64_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    void* pEntry;
};
}

namespace BSTLocklessQueue {
template <class T, unsigned long N, unsigned long M>
class PtrMultiProdCons {
public:
    T* QueueA[8192];
    char pad10000[0x80];
    volatile long uiQueueStart;
    char pad10084[0x7c];
    volatile long uiQueueFetched;
    char pad10104[0x7c];
    volatile long uiQueueEnd;
    char pad10184[0x7c];
    volatile long uiQueueAlloced;

    void Add(T* apElement);
};
}

// src: PC_PDB_2019 0x14000dc20
void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamRequest, 8192, 0>::Add(BSResource::StreamRequest* apElement)
{
    long allocated = uiQueueEnd;
    for (;;) {
        if (((uiQueueStart ^ (allocated + 1)) & 0x1fff) == 0) {
            Sleep(0);
            allocated = uiQueueEnd;
            continue;
        }
        if (_InterlockedCompareExchange(&uiQueueEnd, allocated + 1, allocated) == allocated) {
            break;
        }
        allocated = uiQueueEnd;
    }
    QueueA[allocated & 0x1fff] = apElement;
    long fetched = uiQueueFetched;
    while (QueueA[fetched & 0x1fff]) {
        if (uiQueueFetched == uiQueueEnd) {
            break;
        }
        if (_InterlockedCompareExchange(&uiQueueFetched, fetched + 1, fetched) != fetched) {
            break;
        }
        fetched = uiQueueFetched;
    }
}
}   // namespace f4m_14000dc20

// @f4 0x14000dcf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:620
namespace f4m_14000dcf0 {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BSModelDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate(void* a, void* b, void* c, void* d, char* e)
{
    BSModelDB_DBTraits_Create(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace f4m_14000dcf0

// @f4 0x14000dd30
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_14000dd30 {
extern void BSTArray_DestructItems(void*, int, uint32_t);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSTArray_Clear(uint32_t* self, uint8_t flag)
{
    void* p = (*self & 0x80000000u) ? (void*)(self + 2) : *(void**)(self + 2);
    if (!p) return;
    BSTArray_DestructItems(self, 0, *(uint32_t*)((char*)self + 0x20));
    if (flag) BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    *(uint32_t*)((char*)self + 0x20) = 0;
}
}   // namespace f4m_14000dd30

// @f4 0x14000dfe0
// BSResource::EntryDB<BSModelDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_14000dfe0 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord_14000dfe0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry(void* arena, HandleStateWord_14000dfe0* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_Force_2(uint8_t* arena, HandleStateWord_14000dfe0** slot)
{
    HandleStateWord_14000dfe0* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_14000dfe0

// @f4 0x14000e120
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:94
namespace f4m_14000e120 {
class NiNode;
template <class T> class NiPointer {};
namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> >,
    4096> Traits_14000e120;

extern "C" const Traits_14000e120::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_14000e120::StreamRequestKey Traits_14000e120::RBTNodeAccess::GetKey(const Traits_14000e120::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14000e120
template <>
void BSTIntrusiveRBTree<
    Traits_14000e120::StreamRequest,
    Traits_14000e120::StreamRequestKey,
    Traits_14000e120::RBTNodeAccess>::Insert(
    Traits_14000e120::StreamRequest*& arpTreeRoot,
    Traits_14000e120::StreamRequest* apInsertNode,
    Traits_14000e120::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_14000e120::StreamRequest* pparent;
    Traits_14000e120::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_14000e120::StreamRequestKey& insertKey = Traits_14000e120::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_14000e120::StreamRequestKey& curKey = Traits_14000e120::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_14000e120::StreamRequest* cur = apInsertNode;
        Traits_14000e120::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_14000e120::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_14000e120::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_14000e120::StreamRequest* grandParent = Traits_14000e120::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_14000e120

// @f4 0x14000e4d0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::D   bstlocklessqueue.h:289
namespace f4m_14000e4d0 {
struct QueueE4 {
    void* slots[0x2000];
    volatile long head;
    uint8_t pad0[0x7c];
    volatile long c;
    uint8_t pad1[0x7c];
    volatile long tail;
};

void* BSTLocklessQueue_PtrMultiProdCons_Next(QueueE4* self)
{
    long pos = self->head;
    while (pos != self->tail) {
        if (_InterlockedCompareExchange(&self->head, pos + 1, pos) == pos)
            goto got;
        pos = self->head;
    }
    return nullptr;

got:
    void* result = self->slots[(uint32_t)pos & 0x1fff];
    self->slots[(uint32_t)pos & 0x1fff] = nullptr;

    long cc = self->c;
    if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr) {
        for (;;) {
            if (self->c == self->head)
                break;
            if (_InterlockedCompareExchange(&self->c, cc + 1, cc) != cc)
                break;
            cc = self->c;
            if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr)
                continue;
            break;
        }
    }
    return result;
}
}   // namespace f4m_14000e4d0

// @f4 0x14000e590
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:653
namespace f4m_14000e590 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000e590 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14000e590 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14000e590* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14000e590** ppSlot;
    Entry_14000e590* pEntry;
};

struct LightLock_14000e590 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14000e590 {
    LightLock_14000e590* pLock;
    explicit AutoLightLock_14000e590(LightLock_14000e590& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000e590() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_14000e590 {
    uint64_t data[3];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_14000e590** appDeadHead);
BSResource::StreamRequest_14000e590* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_14000e590* entry);
void __fastcall EntryDBTraits_CArgs_op_assign(BSResource::CArgs_14000e590* dst, const BSResource::CArgs_14000e590* src);
BSResource::StreamRequest_14000e590* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_14000e590* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_14000e590* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_14000e590*& arpDeadHead);
}



namespace BSResource {

struct Streamer_14000e590 {
    uint8_t pad00[0x10000];
    StreamRequest_14000e590 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_14000e590 aArgs[4096];
    LightLock_14000e590 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14000e590* pBestNode;
    StreamRequest_14000e590* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14000e590* PopMatchingEntry(const Entry_14000e590* apEntry, CArgs_14000e590& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14000e590
Entry_14000e590* Streamer_14000e590::PopMatchingEntry(const Entry_14000e590* apEntry, CArgs_14000e590& arArgs) {
    Entry_14000e590* pResult = 0;
    StreamRequest_14000e590* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_14000e590 guard(kLock);
        StreamRequest_14000e590* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            EntryDBTraits_CArgs_op_assign(&arArgs, &aArgs[static_cast<uint32_t>(pReq - aRequests)]);
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_14000e590** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_14000e590* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14000e590

// @f4 0x14000e6f0
// BSResource::EntryQueue<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_14000e6f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_14000e6f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_14000e6f0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_14000e6f0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_14000e6f0* head;         // +0x08
    LinkNode_14000e6f0** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push(LinkQueue_14000e6f0* queue, LinkNode_14000e6f0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_14000e6f0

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

// @f4 0x14000ea20
// BSTSmartPointerIntrusiveRefCount<BSPathingSolution>::Release   bstsmartpointer.h:428
namespace f4m_14000ea20 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTSmartPointerIntrusiveRefCount_Release(long* rc)
{
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, rc, 0);
    }
}
}   // namespace f4m_14000ea20

// @f4 0x14000ea70
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_14000ea70 {
// BSResource::EntryDBBase<...>::BSResource_EntryDBBase_Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void BSResource_EntryDBBase_Release(Entry *apEntry);
};

void EntryDBBase::BSResource_EntryDBBase_Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push(bucket, apEntry);
}
}   // namespace f4m_14000ea70

// @f4 0x14000eac0
// BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> >:   bsresourceentrydb.h:315
namespace f4m_14000eac0 {
class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
    };

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry : public EntryBase {
    public:
        Entry* pNext;
        T Data;
        uint32_t UserFlags;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        static void Release(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

// src: PC_PDB_2019 0x14000eac0
template <>
void BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::Release(ModelEntry* apEntry) {
    if (apEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(apEntry);
        }
    }
}
}   // namespace f4m_14000eac0

// @f4 0x14000eb20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:289
namespace f4m_14000eb20 {
// addr: 0x14000eb20
// src: PC_PDB_2019 0x14000eb20
// src: public symbol name, PC_PDB_2019 0x14000eb20

// BSFixedString
struct BSFixedString_14000eb20
{
    const char* pData;

    ~BSFixedString_14000eb20() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_14000eb20;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_14000eb20* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14000eb20
{
    EntryBase_14000eb20* pHead;
    EntryBase_14000eb20* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push(EntryBase_14000eb20* apEntry) throw();
};

// BSResource::EntryDB for model entries
struct EntryDB_14000eb20
{
    uint8_t pad00000[0x88700];
    EntryQueue_14000eb20 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_14000eb20* DAT_1458cd0a0;

// BSResource::RHandleType
struct RHandle_14000eb20
{
    EntryBase_14000eb20* pEntry;

    RHandle_14000eb20(EntryBase_14000eb20* apEntry) : pEntry(apEntry) {}

    ~RHandle_14000eb20()
    {
        EntryBase_14000eb20* pOld = pEntry;
        if (pOld)
        {
            EntryDB_14000eb20* pDB = DAT_1458cd0a0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_14000eb20*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    BSFixedString_14000eb20 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_14000eb20* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_14000eb20
{
    StreamRequest_14000eb20* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest_14000eb20* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer_14000eb20
{
    StreamRequest_14000eb20* pTable[0x2000];
    StreamRequest_14000eb20 objects[0x1000];
    PtrMultiProdCons_14000eb20 freeList;
    PtrMultiProdCons_14000eb20 queue;
    CArgs_14000eb20 cargs[0x1000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest(StreamRequest_14000eb20* apReq);
};

void Streamer_14000eb20::BSResource_Streamer_ReleaseRequest(StreamRequest_14000eb20* apReq)
{
    RHandle_14000eb20 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_14000eb20();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add(apReq);
}
}   // namespace f4m_14000eb20

// @f4 0x14000ecd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArg   bstintrusiverbtree.h:204
namespace f4m_14000ecd0 {
struct _14000ecd0_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);

struct _14000ecd0_Node {
    uint8_t pad_0[0x10];
    _14000ecd0_Node* left;
    _14000ecd0_Node* right;
    _14000ecd0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_14000ecd0(_14000ecd0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _14000ecd0_Node** rootPtr = z->root;
    _14000ecd0_Node* leftNode = z->left;
    _14000ecd0_Node* y = z;
    _14000ecd0_Node* fixNode;
    _14000ecd0_Node* fixParent;
    _14000ecd0_Node* fn;
    _14000ecd0_Node* fp;
    _14000ecd0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_14000ecd0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _14000ecd0_Node* zParent = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_14000ecd0

// @f4 0x14000eea0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:540
namespace f4m_14000eea0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000eea0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14000eea0(const Entry_14000eea0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14000eea0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14000eea0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14000eea0* pEntry;
};

struct LightLock_14000eea0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14000eea0 {
    LightLock_14000eea0* pLock;
    explicit AutoLightLock_14000eea0(LightLock_14000eea0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000eea0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14000eea0* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_14000eea0* entry);
BSResource::StreamRequest_14000eea0* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_14000eea0* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_14000eea0* node);
void __fastcall BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_14000eea0* req);
BSResource::StreamRequest_14000eea0* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
void __fastcall BSResource_Streamer_TableInsert(void* streamer, BSResource::StreamRequest_14000eea0* req);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_14000eea0*& deadHead);
}

namespace BSResource {

struct Streamer_14000eea0 {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x38400];
    LightLock_14000eea0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14000eea0* pCurrent;

    void RescheduleEntry(Entry_14000eea0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14000eea0
void Streamer_14000eea0::RescheduleEntry(Entry_14000eea0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14000eea0* pDeadHead = 0;
    {
        AutoLightLock_14000eea0 guard(kLock);
        StreamRequest_14000eea0* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate(pReq);
                }
                BSTIntrusiveRBTree_Remove(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest(this, pReq);
            }
        } else {
            for (StreamRequest_14000eea0* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
                _mm_mfence();
                if (IsPending_14000eea0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest(this, pQReq);
                    BSResource_Streamer_TableInsert(this, pQReq);
                    continue;
                }
                StreamRequest_14000eea0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14000eea0

// @f4 0x14000f080
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:325
namespace f4m_14000f080 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x88488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_14000f080

// @f4 0x14000f140
// BSPathingStart::SetLocation   bspathingstart.h:82
namespace f4m_14000f140 {
struct S140 { uint8_t pad[0x2b]; uint8_t flag; };
void BSPathingLocation_op_assign(void*);
void BSPathingStart_SetLocation(S140* self)
{
    uint8_t saved = self->flag;
    BSPathingLocation_op_assign(self);
    self->flag = saved;
}
}   // namespace f4m_14000f140

// @f4 0x14000f170
// BSPathingRequest::SetOrigin   bspathingrequest.h:125
namespace f4m_14000f170 {
struct S170 { uint8_t pad[0x2b]; uint8_t flag; };
void BSPathingLocation_op_assign(void*);
void BSPathingRequest_SetOrigin(void* p)
{
    S170* self = (S170*)((char*)p + 0x10);
    uint8_t saved = self->flag;
    BSPathingLocation_op_assign(self);
    self->flag = saved;
}
}   // namespace f4m_14000f170

// @f4 0x14000f250
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:222
namespace f4m_14000f250 {
void* BSResource_Streamer_TableFind(const uint8_t* table, uint64_t key)
{
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x884a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x1fff;
    void* result = 0;
    uint32_t probes = 0x2000;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x88498)) {
            if (*reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x1fff;
        --probes;
    }

    return result;
}
}   // namespace f4m_14000f250

// @f4 0x14000f2d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:191
namespace f4m_14000f2d0 {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert(Table* table, Node* node) {
    uint32_t index = (uint32_t)((node->hash >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    for (uint32_t i = 0x2000; found == 0x2000 && i; --i) {
        Node* b = table->buckets[index];
        if (!b || b == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x1fff;
    }
    Node** slot = &table->buckets[found];
    node->slot = slot;
    *slot = node;
    ++table->count;
}
}   // namespace f4m_14000f2d0

// @f4 0x14000f340
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:211
namespace f4m_14000f340 {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableRemove(Table* table, Node* node) {
    *node->slot = table->sentinel;
    node->slot = nullptr;
    --table->count;
}
}   // namespace f4m_14000f340

// @f4 0x14000f360
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:352
namespace f4m_14000f360 {
struct Sf360 { char pad[0x88490]; void* p; };
void* BSTIntrusiveRBTree_Iterate(void*);
void BSTIntrusiveRBTree_Remove(void*);
void BSResource_Streamer_UnscheduleRequest(Sf360* self, void* p)
{
    if (p == self->p) self->p = BSTIntrusiveRBTree_Iterate(p);
    BSTIntrusiveRBTree_Remove(p);
}
}   // namespace f4m_14000f360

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

// @f4 0x1429a0040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a0050 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a0050

// @f4 0x1429a0050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a0060 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a0060

// @f4 0x1429a0060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a0070 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a0070

// @f4 0x1429a0070
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a0080 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a0080

// @f4 0x1429a0090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a00a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a00a0

// @f4 0x1429a00b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a00c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a00c0

// @f4 0x1429a00c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a00d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a00d0

// @f4 0x1429a00e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a00f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a00f0

// @f4 0x1429a0100
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a0110 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a0110

// @f4 0x1429a0120
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a0130 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a0130

// @f4 0x1429a0140
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a0150 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cd094;
extern "C" float DAT_1458cd098;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cd094 = v;
    DAT_1458cd098 = v;
}
}   // namespace f4m_1429a0150

// @f4 0x1429a0170
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a0180 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1458cd084;
extern float DAT_1458cd088;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float defaultComponent = fHk2BSScaleSC;
    vHk2BSScaleSC_f = defaultComponent;
    DAT_1458cd084 = defaultComponent;
    DAT_1458cd088 = defaultComponent;
}
}   // namespace f4m_1429a0180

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

// @f4 0x142b51810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b51820

// @f4 0x142b51820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b51830

// @f4 0x142b51830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b51840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b51840

// @f4 0x142b51840
// `BSPathManager::QInstance'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142b51850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd0a8;
void BSPathManager_dtor(void *object);

void QInstance_2_destroy_instance_2() { BSPathManager_dtor(&DAT_1458cd0a8); }
}   // namespace f4m_142b51850
