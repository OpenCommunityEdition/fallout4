// The inline functions and templates of headers that the original's compiler wrote out for TutorialMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::ConstructItems<DEFAULT_OBJECT const &>(unsigned int, unsigned int, DEFAULT_OBJECT const &);
template unsigned int SortedInsert<DEFAULT_OBJECT, BSTArrayHeapAllocator>(BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> &, DEFAULT_OBJECT const &);
template BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::~BSTArray();
template DEFAULT_OBJECT & BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::operator[](unsigned int);
template DEFAULT_OBJECT const & BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::Insert(unsigned int, DEFAULT_OBJECT const &);
template bool BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
