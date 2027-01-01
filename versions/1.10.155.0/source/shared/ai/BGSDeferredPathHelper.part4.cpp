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
