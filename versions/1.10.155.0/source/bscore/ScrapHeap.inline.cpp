// The inline functions and templates of headers that the original's compiler wrote out for ScrapHeap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ScrapHeap;
#endif

#include "bscore/bscoreutils.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/scrapheap.h"
#include "bscore/scrapheap.local.h"
#include "bscore/win32/bscorememory_win32.inl"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<ScrapHeap::FreeTreeNode *>(ScrapHeap::FreeTreeNode *&, ScrapHeap::FreeTreeNode *&);
template ScrapHeap::FreeTreeNode *&& std::move<ScrapHeap::FreeTreeNode *&>(ScrapHeap::FreeTreeNode *&);
template struct Emit<bool (*)(const char *, void *, unsigned __int64, unsigned int, bool), &BSPlatformVirtualCommit>;
template struct Emit<bool (*)(void *, unsigned __int64), &BSPlatformVirtualDeCommit>;
template struct Emit<void (*)(void *), &BSPlatformVirtualFree>;
template struct Emit<void * (*)(const char *, unsigned __int64, bool, unsigned int, bool), &BSPlatformVirtualReserve>;
template ScrapHeap::FreeTreeNode * BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>::GetSuccessor(ScrapHeap::FreeTreeNode *);
