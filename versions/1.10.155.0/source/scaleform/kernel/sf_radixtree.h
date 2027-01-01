#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

// An intrusive tree that is ordered by the bits of a key, the highest first. Accessor finds the key and the links in a node.
template <class NodeType, class Accessor>
class RadixTree {
public:
    NodeType *Root;

    RadixTree() : Root(0) { }

    void Clear() { Root = 0; }

    // Returns null, or the node that already has the key.
    NodeType *Insert(NodeType *node) {
        Accessor::ClearLinks(node);

        if (!Root) {
            Root = node;
            // A node is in the tree when it has a parent.
            Accessor::SetParent(node, (NodeType *)&Root);
        } else {
            NodeType *head = Root;
            UPInt bitMask = Accessor::GetKey(node);
            for (;;) {
                if (Accessor::GetKey(head) == Accessor::GetKey(node))
                    return head;
                UPInt bit = (bitMask >> (sizeof(UPInt) * 8 - 1)) & 1;
                NodeType **child = Accessor::GetChildPtr(head, bit);
                bitMask <<= 1;
                if (*child != 0) {
                    head = *child;
                } else {
                    *child = node;
                    Accessor::SetParent(node, head);
                    break;
                }
            }
        }
        return 0;
    }

    // Puts leaf in the place of node.
    void Remove(NodeType *node, NodeType *leaf) {
        NodeType *parent = Accessor::GetParent(node);
        if (parent) {
            if (node == Root)
                Root = leaf;
            else
                Accessor::SetChild(parent, Accessor::GetChild(parent, 0) != node, leaf);

            if (leaf) {
                Accessor::SetParent(leaf, parent);
                NodeType *child = Accessor::GetChild(node, 0);
                if (child) {
                    Accessor::SetChild(leaf, 0, child);
                    Accessor::SetParent(child, leaf);
                }
                child = Accessor::GetChild(node, 1);
                if (child) {
                    Accessor::SetChild(leaf, 1, child);
                    Accessor::SetParent(child, leaf);
                }
            }
        }
        Accessor::ClearLinks(node);
    }

    void Remove(NodeType *node) {
        NodeType *leaf;
        NodeType **leafPtr;
        if ((leaf = *(leafPtr = Accessor::GetChildPtr(node, 1))) != 0 || (leaf = *(leafPtr = Accessor::GetChildPtr(node, 0))) != 0) {
            // Any leaf below the node can take its place.
            NodeType **childPtr;
            while (*(childPtr = Accessor::GetChildPtr(leaf, 1)) != 0 || *(childPtr = Accessor::GetChildPtr(leaf, 0)) != 0)
                leaf = *(leafPtr = childPtr);
            *leafPtr = 0;
        }
        Remove(node, leaf);
    }

    const NodeType *FindEqual(UPInt key) const {
        const NodeType *node = Root;
        UPInt bits = key;
        while (node && Accessor::GetKey(node) != key) {
            node = Accessor::GetChild(node, (bits >> (sizeof(UPInt) * 8 - 1)) & 1);
            bits <<= 1;
        }
        return node;
    }

    static const NodeType *GetLeftmost(const NodeType *node) { return Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0); }
    static const NodeType *GetRightmost(const NodeType *node) { return Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0); }

    // The node with the lowest key that is not less than key.
    const NodeType *FindGrEq(UPInt key) const {
        const NodeType *bestNode = 0;
        UPInt bestDiff = ~UPInt(0);
        const NodeType *node = Root;
        if (node) {
            const NodeType *right = 0;
            UPInt bits = key;
            for (;;) {
                UPInt diff = Accessor::GetKey(node) - key;
                if (Accessor::GetKey(node) >= key && diff < bestDiff) {
                    bestNode = node;
                    bestDiff = diff;
                    if (diff == 0)
                        return node;
                }
                const NodeType *child = Accessor::GetChild(node, 1);
                node = Accessor::GetChild(node, (bits >> (sizeof(UPInt) * 8 - 1)) & 1);
                if (child && child != node)
                    right = child;
                if (!node)
                    break;
                bits <<= 1;
            }

            // The smallest of the last subtree to the right of the path.
            while (right) {
                UPInt diff = Accessor::GetKey(right) - key;
                if (Accessor::GetKey(right) >= key && diff < bestDiff) {
                    bestDiff = diff;
                    bestNode = right;
                }
                right = GetLeftmost(right);
            }
        }
        return bestNode;
    }

    // The node with the highest key that is not greater than key.
    const NodeType *FindLeEq(UPInt key) const {
        const NodeType *bestNode = 0;
        UPInt bestDiff = ~UPInt(0);
        const NodeType *node = Root;
        if (node) {
            const NodeType *left = 0;
            UPInt bits = key;
            for (;;) {
                UPInt diff = key - Accessor::GetKey(node);
                if (Accessor::GetKey(node) <= key && diff < bestDiff) {
                    bestNode = node;
                    bestDiff = diff;
                    if (diff == 0)
                        return node;
                }
                const NodeType *child = Accessor::GetChild(node, 0);
                node = Accessor::GetChild(node, (bits >> (sizeof(UPInt) * 8 - 1)) & 1);
                if (child && child != node)
                    left = child;
                if (!node)
                    break;
                bits <<= 1;
            }

            while (left) {
                UPInt diff = key - Accessor::GetKey(left);
                if (Accessor::GetKey(left) <= key && diff < bestDiff) {
                    bestDiff = diff;
                    bestNode = left;
                }
                left = GetRightmost(left);
            }
        }
        return bestNode;
    }
};

// The same with any number of nodes for a key. They are in a ring, one of them in the tree.
template <class NodeType, class Accessor>
class RadixTreeMulti {
public:
    RadixTree<NodeType, Accessor> Tree;

    void Insert(NodeType *node) {
        node->pPrev = node->pNext = node;
        NodeType *root = Tree.Insert(node);
        if (root) {
            node->pPrev = root;
            node->pNext = root->pNext;
            root->pNext = node;
            node->pNext->pPrev = node;
        }
    }

    void Remove(NodeType *node) {
        NodeType *prev = node->pPrev;
        if (prev != node) {
            NodeType *next = node->pNext;
            next->pPrev = prev;
            prev->pNext = next;
            if (Accessor::GetParent(node))
                Tree.Remove(node, prev);
        } else {
            Tree.Remove(node);
        }
    }

    const NodeType *FindBestGrEq(UPInt key) { return Tree.FindGrEq(key); }
    const NodeType *FindBestLeEq(UPInt key) { return Tree.FindLeEq(key); }

    // Takes a node out of the tree.
    NodeType *PullBestGrEq(UPInt key) {
        NodeType *node = (NodeType *)Tree.FindGrEq(key);
        if (node) {
            node = node->pNext;
            Remove(node);
        }
        return node;
    }

    NodeType *PullBestLeEq(UPInt key) {
        NodeType *node = (NodeType *)Tree.FindLeEq(key);
        if (node) {
            node = node->pNext;
            Remove(node);
        }
        return node;
    }
};

}  // namespace Scaleform
