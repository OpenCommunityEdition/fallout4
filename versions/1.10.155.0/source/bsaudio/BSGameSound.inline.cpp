// The inline functions and templates of headers that the original's compiler wrote out for BSGameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsaudio/bsaudiodatasrc.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount>();
template BSAudioDataSrcBase * BSTSmartPointerIntrusiveRefCount<BSAudioDataSrcBase>::Acquire(BSAudioDataSrcBase *);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetLast() const;
