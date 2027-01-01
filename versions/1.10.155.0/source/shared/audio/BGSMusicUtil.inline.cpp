// The inline functions and templates of headers that the original's compiler wrote out for BGSMusicUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmusic/bsimusictrack.h"

template BSIMusicTrack *const & BSTArrayConstIterator<BSIMusicTrack *>::operator*() const;
template BSTArrayConstIterator<BSIMusicTrack *> & BSTArrayConstIterator<BSIMusicTrack *>::operator++();
template BSTArrayConstIterator<BSIMusicTrack *> BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSIMusicTrack *> BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator>::end() const;
