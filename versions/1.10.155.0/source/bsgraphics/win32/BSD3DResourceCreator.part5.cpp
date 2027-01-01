#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4c700
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAcce   bstintrusiverbtree.h:491
namespace f4m_141d4c710 {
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

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_right;
    RbNode* lr = l->m_left;
    unsigned __int64 parent2 = node->m_parentColor;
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
}   // namespace f4m_141d4c710

// @f4 0x141d4c840
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::Rotate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::LeftRight   bstintrusiverbtree.h:436
namespace f4m_141d4c850 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[1]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[0];
    pivot[0] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[1] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[0] == original) {
        parent[0] = replacement;
    } else {
        parent[1] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}
}   // namespace f4m_141d4c850

// @f4 0x141d4c8a0
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::Rotate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::LeftRight   bstintrusiverbtree.h:436
namespace f4m_141d4c8b0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38_141d4c8b0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[5]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[4];
    pivot[4] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[5] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[4] == original) {
        parent[4] = replacement;
    } else {
        parent[5] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141d4c8b0

// @f4 0x141d4c910
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::Rotate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RightLeft   bstintrusiverbtree.h:436
namespace f4m_141d4c920 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18_141d4c920(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[0]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[1];
    pivot[1] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[0] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[1] == original) {
        parent[1] = replacement;
    } else {
        parent[0] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}
}   // namespace f4m_141d4c920

// @f4 0x141d4c970
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::Rotate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::RightLeft   bstintrusiverbtree.h:436
namespace f4m_141d4c980 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38_141d4c980(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[4]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[5];
    pivot[5] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[4] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[5] == original) {
        parent[5] = replacement;
    } else {
        parent[4] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141d4c980

// @f4 0x141d4c9e0
// std::move<`anonymous namespace'::StoreBlock * &>   type_traits:1790
namespace f4m_141d4c9f0 {
void* std_move(void* value)
{
    return value;
}
}   // namespace f4m_141d4c9f0
