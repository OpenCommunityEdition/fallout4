// The inline functions and templates of headers that the original's compiler wrote out for BSGameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGameSound;
class __declspec(dllexport) BSISoundOutputModel;

#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSAudioDataSrcBase * BSTSmartPointerIntrusiveRefCount<BSAudioDataSrcBase>::Acquire(BSAudioDataSrcBase *);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetLast() const;
