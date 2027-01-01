// The inline functions and templates of headers that the original's compiler wrote out for BSHTMLCallbackHash.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#endif

#ifdef BETAVERSION
template void BSTArray<void (*)(), BSTArrayHeapAllocator>::ConstructItems<void (*const &)()>(unsigned int, unsigned int, void (*const &)());
template BSTArray<void (*)(), BSTArrayHeapAllocator>::BSTArray<void (*)(), BSTArrayHeapAllocator>();
template BSTArray<void (*)(), BSTArrayHeapAllocator>::~BSTArray<void (*)(), BSTArrayHeapAllocator>();
template unsigned int BSTArray<void (*)(), BSTArrayHeapAllocator>::Add(void (*const &)());
template unsigned int BSTArray<void (*)(), BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<void (*)(), BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<void (*)(), BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
