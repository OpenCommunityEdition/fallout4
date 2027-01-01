// The inline functions and templates of headers that the original's compiler wrote out for MiscStats.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/misc/miscstats.local.h"

template void BSTArray<MiscStat, BSTArrayHeapAllocator>::ConstructItems<MiscStat const &>(unsigned int, unsigned int, MiscStat const &);
template BSTArray<MiscStat, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<MiscStat>::BSTArrayConstIterator(MiscStat const *);
template BSTArrayIterator<MiscStat>::BSTArrayIterator(MiscStat *);
template BSTArray<MiscStat, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<MiscStat>::~BSTArrayConstIterator();
template BSTArrayIterator<MiscStat>::~BSTArrayIterator();
template bool BSTArrayConstIterator<MiscStat>::operator!=(BSTArrayConstIterator<MiscStat> const &) const;
template MiscStat & BSTArray<MiscStat, BSTArrayHeapAllocator>::operator[](unsigned int);
template MiscStat & BSTArrayIterator<MiscStat>::operator*() const;
template BSTArrayIterator<MiscStat> & BSTArrayIterator<MiscStat>::operator++();
template unsigned int BSTArray<MiscStat, BSTArrayHeapAllocator>::Add(MiscStat const &);
template unsigned int BSTArray<MiscStat, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MiscStat, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MiscStat, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTArrayIterator<MiscStat> BSTArray<MiscStat, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<MiscStat> BSTArray<MiscStat, BSTArrayHeapAllocator>::end();
