#pragma once
#include "bscore/scrapheap.h"

namespace `anonymous-namespace' {

struct FreeTreeNodeAccess {
    static bool IsBlack(const ScrapHeap::FreeTreeNode *);
    static bool IsRed(const ScrapHeap::FreeTreeNode *);
    static void SetBlack(ScrapHeap::FreeTreeNode *, bool);
    static void SetRed(ScrapHeap::FreeTreeNode *, bool);
    static ScrapHeap::FreeTreeNode * QParent(const ScrapHeap::FreeTreeNode *);
    static void SetParent(ScrapHeap::FreeTreeNode *, ScrapHeap::FreeTreeNode *);
    static ScrapHeap::FreeTreeNode * QLeftChild(const ScrapHeap::FreeTreeNode *);
    static ScrapHeap::FreeTreeNode * QRightChild(const ScrapHeap::FreeTreeNode *);
    static void SetLeftChild(ScrapHeap::FreeTreeNode *, ScrapHeap::FreeTreeNode *);
    static void SetRightChild(ScrapHeap::FreeTreeNode *, ScrapHeap::FreeTreeNode *);
    static ScrapHeap::FreeTreeNode ** QRootPtr(const ScrapHeap::FreeTreeNode *);
    static void SetRootPtr(ScrapHeap::FreeTreeNode *, ScrapHeap::FreeTreeNode **);
    static unsigned __int64 QMaxKeyValue();
    static const unsigned __int64 QKey(const ScrapHeap::FreeTreeNode *);
    static const unsigned __int64 BlackBitMaskC;
};

}  // namespace `anonymous-namespace'
