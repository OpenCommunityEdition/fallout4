#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141cb18d0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned _   bstintrusiverbtree.h:436
namespace f4m_141cb18e0 {
struct TreeNode
{
    void* key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    std::aligned_storage<0x18, 8>::type subtreeState;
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
    void BSTIntrusiveRBTree_Rotate_2(TreeNode* node);
};

void Tree::BSTIntrusiveRBTree_Rotate_2(TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* moved = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = moved;
    if (moved)
        moved->SetParent(node);

    if (!parent)
        root = pivot;
    else if (parent->left == node)
        parent->left = pivot;
    else
        parent->right = pivot;

    pivot->SetParent(parent);
}
}   // namespace f4m_141cb18e0

// @f4 0x141cb19e0
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Rotate<BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned _   bstintrusiverbtree.h:436
namespace f4m_141cb19f0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38_141cb19f0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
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
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141cb19f0

// @f4 0x141cb9160
// BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock,unsigned __int64,BSTextureStreamer::LocalHeap::FreeBlockAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141cb9170 {
struct TaggedRBNode_141cb9170 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb9170* left;
    TaggedRBNode_141cb9170* right;
    TaggedRBNode_141cb9170** rootPtr;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb9170* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb9170*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb9170* p) {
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

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141cb9170(TaggedRBNode_141cb9170* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141cb9170** rootPtr = node->rootPtr;
    TaggedRBNode_141cb9170* x;
    TaggedRBNode_141cb9170* xParent;
    TaggedRBNode_141cb9170* y = node;
    TaggedRBNode_141cb9170* cx;
    TaggedRBNode_141cb9170* cp;

    TaggedRBNode_141cb9170* left = node->left;
    TaggedRBNode_141cb9170* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141cb9170* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_3(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141cb9170

// @f4 0x141cba1c0
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetParent   bstexturestreamer.cpp:728
namespace f4m_141cba1d0 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};



void LocalHeap_FreeBlockAccess_SetParent(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u38 = apThis->u38 & 1;
	apThis->u38 = apThis->u38 | auiArg1;
}
}   // namespace f4m_141cba1d0
