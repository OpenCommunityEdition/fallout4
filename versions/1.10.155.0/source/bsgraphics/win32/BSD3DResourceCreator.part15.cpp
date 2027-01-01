#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4bb70
// BSD3DResourceCreator::AddRequestToObject<BSGraphics::Texture>   bsd3dresourcecreator.cpp:795
namespace f4m_141d4bb80 {
struct Engine {
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t counter;
};

struct Result {
    uint8_t unknown000[0x20];
    HANDLE* slot;
    uint8_t unknown028[0x8];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject(Engine* engine, Result* result)
{
    int64_t index = InterlockedIncrement64(&engine->counter);
    HANDLE* slot = &engine->events[index & 0xfff];
    ResetEvent(*slot);
    result->slot = slot;
    InterlockedIncrement(&result->count);
}
}   // namespace f4m_141d4bb80

// @f4 0x141d4bc80
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::Iterate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::LeftRigh   bstintrusiverbtree.h:45
namespace f4m_141d4bc90 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38_141d4bc90(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[5]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[4]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[4]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[4] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141d4bc90

// @f4 0x141d4bcf0
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::Iterate<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RightLef   bstintrusiverbtree.h:45
namespace f4m_141d4bd00 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindPreviousTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[0]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[1]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[1]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[1] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141d4bd00

// @f4 0x141d4bd60
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAcce   bstintrusiverbtree.h:547
namespace f4m_141d4bd70 {
struct TaggedRBNode_141d4bd70 {
    TaggedRBNode_141d4bd70* left;
    TaggedRBNode_141d4bd70* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4bd70* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4bd70*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4bd70* p) {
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

extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70* node);

static inline void RotateInline(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70* node) {
    TaggedRBNode_141d4bd70* y = node->right;
    TaggedRBNode_141d4bd70* p = node->GetParent();
    TaggedRBNode_141d4bd70* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141d4bd70(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70*& x, TaggedRBNode_141d4bd70*& xParent) {
    TaggedRBNode_141d4bd70* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141d4bd70* wl = w->left;
    TaggedRBNode_141d4bd70* wr = w->right;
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
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4bd70

// @f4 0x141d4bf10
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAcce   bstintrusiverbtree.h:547
namespace f4m_141d4bf20 {
struct TaggedRBNode_141d4bf20 {
    TaggedRBNode_141d4bf20** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141d4bf20* left;
    TaggedRBNode_141d4bf20* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4bf20* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4bf20*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4bf20* p) {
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

extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node);
extern void BSTIntrusiveRBTree_Rotate_3(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node);

static inline void RotateInline(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node) {
    TaggedRBNode_141d4bf20* y = node->right;
    TaggedRBNode_141d4bf20* p = node->GetParent();
    TaggedRBNode_141d4bf20* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141d4bf20(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20*& x, TaggedRBNode_141d4bf20*& xParent) {
    TaggedRBNode_141d4bf20* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141d4bf20* wl = w->left;
    TaggedRBNode_141d4bf20* wr = w->right;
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
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_3(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4bf20
