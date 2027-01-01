// The inline functions and templates of headers that the original's compiler wrote out for BSGameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGameSound;
class __declspec(dllexport) BSISoundOutputModel;

#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bssystem/bstsmartpointer.h"

template unsigned int FindFirstGreaterThanSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &);
template unsigned int FindFirstGreaterThanSorted<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &);
template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSAudioDataSrcBase * BSTSmartPointerIntrusiveRefCount<BSAudioDataSrcBase>::Acquire(BSAudioDataSrcBase *);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetLast() const;
