#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4c050
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAcce   bstintrusiverbtree.h:547
namespace f4m_141d4c060 {
struct TaggedRBNode_141d4c060 {
    TaggedRBNode_141d4c060* left;
    TaggedRBNode_141d4c060* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4c060* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4c060*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4c060* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060* node);

static inline void RotateInline(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060* node) {
    TaggedRBNode_141d4c060* y = node->left;
    TaggedRBNode_141d4c060* p = node->GetParent();
    TaggedRBNode_141d4c060* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141d4c060(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060*& x, TaggedRBNode_141d4c060*& xParent) {
    TaggedRBNode_141d4c060* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141d4c060* wl = w->right;
    TaggedRBNode_141d4c060* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4c060

// @f4 0x141d4c200
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAcce   bstintrusiverbtree.h:547
namespace f4m_141d4c210 {
struct TaggedRBNode_141d4c210 {
    TaggedRBNode_141d4c210** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141d4c210* left;
    TaggedRBNode_141d4c210* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4c210* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4c210*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4c210* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node);
extern void BSTIntrusiveRBTree_Rotate_3(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node);

static inline void RotateInline(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node) {
    TaggedRBNode_141d4c210* y = node->left;
    TaggedRBNode_141d4c210* p = node->GetParent();
    TaggedRBNode_141d4c210* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141d4c210(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210*& x, TaggedRBNode_141d4c210*& xParent) {
    TaggedRBNode_141d4c210* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141d4c210* wl = w->right;
    TaggedRBNode_141d4c210* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_2(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_3(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4c210

// @f4 0x141d4c340
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAcce   bstintrusiverbtree.h:491
namespace f4m_141d4c350 {
struct Node_141d4c350
{
    Node_141d4c350* unk00;              
    Node_141d4c350* unk08;              
    uint64_t unk10;                     
    uintptr_t link;                     
};

static inline bool invertedBit_141d4c350(Node_141d4c350* node)
{
    uint8_t bits = (uint8_t)node->link;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline Node_141d4c350* parentOf_141d4c350(Node_141d4c350* node)
{
    return (Node_141d4c350*)(node->link & ~(uintptr_t)1);
}

static inline void setParent_141d4c350(Node_141d4c350* node, Node_141d4c350* parent)
{
    node->link = (node->link & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c350
bool BSTIntrusiveRBTree_ResolveInsertUpwards(Node_141d4c350** root, Node_141d4c350** a, Node_141d4c350** b, Node_141d4c350* node)
{
    Node_141d4c350* right = node->unk08;
    if (right != 0 && invertedBit_141d4c350(right))
    {
        Node_141d4c350* first = *b;
        first->link |= 1;
        right->link |= 1;
        Node_141d4c350* p = parentOf_141d4c350(node);
        *b = p;
        if (p == 0)
            return true;
        *a = node;
        node->link &= ~(uintptr_t)1;
        return (*b)->link & 1;
    }

    Node_141d4c350* cur = *b;
    Node_141d4c350* next = cur->unk08;
    if (*a == next)
    {
        Node_141d4c350* carry = next->unk00;
        uintptr_t bits = cur->link;
        next->unk00 = cur;
        setParent_141d4c350(cur, next);
        Node_141d4c350* p = (Node_141d4c350*)(bits & ~(uintptr_t)1);
        cur->unk08 = carry;
        if (carry != 0)
            setParent_141d4c350(carry, cur);
        if (p == 0)
            *root = next;
        else if (p->unk00 == cur)
            p->unk00 = next;
        else
            p->unk08 = next;
        setParent_141d4c350(next, p);
        Node_141d4c350* oldA = *a;
        Node_141d4c350* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    Node_141d4c350* last = *b;
    last->link |= 1;
    uintptr_t pv = node->link & ~(uintptr_t)1;
    (&node->link)[0] = pv;
    Node_141d4c350* left = (&node->unk00)[0];
    Node_141d4c350* p = (Node_141d4c350*)(pv & ~(uintptr_t)1);
    Node_141d4c350* pAgain = (Node_141d4c350*)((&node->link)[0] & ~(uintptr_t)1);
    Node_141d4c350* inner = left->unk08;
    left->unk08 = node;
    setParent_141d4c350(node, left);
    node->unk00 = inner;
    if (inner != 0)
        setParent_141d4c350(inner, node);
    if (p == 0)
    {
        *root = left;
        setParent_141d4c350(left, pAgain);
        return true;
    }
    if (p->unk08 == node)
    {
        p->unk08 = left;
        setParent_141d4c350(left, p);
        return true;
    }
    p->unk00 = left;
    setParent_141d4c350(left, p);
    return true;
}
}   // namespace f4m_141d4c350

// @f4 0x141d4c480
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAcce   bstintrusiverbtree.h:491
namespace f4m_141d4c490 {
struct RbNode {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    RbNode* m_left;         // 0x20
    RbNode* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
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
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_left;
    RbNode* lr = l->m_right;
    unsigned __int64 parent2 = node->m_parentColor;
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
}   // namespace f4m_141d4c490

// @f4 0x141d4c5c0
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAcce   bstintrusiverbtree.h:491
namespace f4m_141d4c5d0 {
struct Node_141d4c5d0
{
    Node_141d4c5d0* left;
    Node_141d4c5d0* right;
    uint64_t unk10;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent_141d4c5d0(Node_141d4c5d0* node, Node_141d4c5d0* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c5d0
bool BSTIntrusiveRBTree_ResolveInsertUpwards_3(Node_141d4c5d0** result, Node_141d4c5d0** second, Node_141d4c5d0** root, Node_141d4c5d0* node)
{
    Node_141d4c5d0* left = node->left;
    if (left != 0 && ((uint8_t)~left->flag & 1))
    {
        (*root)->parent |= 1;
        left->parent |= 1;
        uintptr_t parentBits = node->parent & ~(uintptr_t)1;
        *root = (Node_141d4c5d0*)parentBits;
        if (parentBits == 0)
            return true;
        *second = node;
        node->parent &= ~(uintptr_t)1;
        return (*root)->parent & 1;
    }

    Node_141d4c5d0* currentRoot = *root;
    Node_141d4c5d0* rootLeft = currentRoot->left;
    if (*second == rootLeft)
    {
        Node_141d4c5d0* pivot = rootLeft;
        Node_141d4c5d0* pivotNext = pivot->right;
        uintptr_t oldParent = currentRoot->parent;
        pivot->right = currentRoot;
        SetParent_141d4c5d0(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->left = pivotNext;
        if (pivotNext != 0)
            SetParent_141d4c5d0(pivotNext, currentRoot);
        if (oldParent == 0)
            *result = pivot;
        else if (((Node_141d4c5d0*)oldParent)->right == currentRoot)
            ((Node_141d4c5d0*)oldParent)->right = pivot;
        else
            ((Node_141d4c5d0*)oldParent)->left = pivot;
        SetParent_141d4c5d0(pivot, (Node_141d4c5d0*)oldParent);

        Node_141d4c5d0* savedSecond = *second;
        Node_141d4c5d0* savedRoot = *root;
        *root = savedSecond;
        *second = savedRoot;
    }

    (*root)->parent |= 1;
    uintptr_t pv = node->parent & ~(uintptr_t)1;
    (&node->parent)[0] = pv;
    Node_141d4c5d0* child = (&node->right)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    Node_141d4c5d0* parentAgain = (Node_141d4c5d0*)((&node->parent)[0] & ~(uintptr_t)1);
    Node_141d4c5d0* childLeft = child->left;
    child->left = node;
    SetParent_141d4c5d0(node, child);
    node->right = childLeft;
    if (childLeft != 0)
        SetParent_141d4c5d0(childLeft, node);

    if (parentBits == 0)
    {
        *result = child;
        SetParent_141d4c5d0(child, parentAgain);
        return true;
    }
    if (((Node_141d4c5d0*)parentBits)->left == node)
    {
        ((Node_141d4c5d0*)parentBits)->left = child;
        SetParent_141d4c5d0(child, (Node_141d4c5d0*)parentBits);
        return true;
    }
    ((Node_141d4c5d0*)parentBits)->right = child;
    SetParent_141d4c5d0(child, (Node_141d4c5d0*)parentBits);
    return true;
}
}   // namespace f4m_141d4c5d0
