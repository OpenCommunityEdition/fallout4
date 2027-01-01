// The inline functions and templates of headers that the original's compiler wrote out for ScrapHeap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoreutils.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/scrapheap.h"
#include "bscore/scrapheap.local.h"

template void BSSwap<ScrapHeap::FreeTreeNode *>(ScrapHeap::FreeTreeNode *&, ScrapHeap::FreeTreeNode *&);
template ScrapHeap::FreeTreeNode *&& std::move<ScrapHeap::FreeTreeNode *&>(ScrapHeap::FreeTreeNode *&);
template ScrapHeap::FreeTreeNode * BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>::GetSuccessor(ScrapHeap::FreeTreeNode *);
