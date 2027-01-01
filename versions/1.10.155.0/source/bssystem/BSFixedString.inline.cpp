// The inline functions and templates of headers that the original's compiler wrote out for BSFixedString.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#endif

#ifdef BETAVERSION
template void BSSwap<BSStringPool::Entry *>(BSStringPool::Entry *&, BSStringPool::Entry *&);
template BSStringPool::Entry *&& std::move<BSStringPool::Entry *&>(BSStringPool::Entry *&);
template BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::BSTArray();
template BSFixedStringCS & BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFixedStringW & BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::AddUninitialized();
#endif
