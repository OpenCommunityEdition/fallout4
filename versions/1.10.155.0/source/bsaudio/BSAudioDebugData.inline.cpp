// The inline functions and templates of headers that the original's compiler wrote out for BSAudioDebugData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template unsigned int BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::Add<BSGameSound const &>(BSGameSound const &);
#ifndef BETAVERSION
template void BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::ConstructItems<BSGameSound const &>(unsigned int, unsigned int, BSGameSound const &);
#endif
#ifndef BETAVERSION
template BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::AddUninitialized();
#endif
template struct Emit<unsigned short (BSGameSound::*)() const, &BSGameSound::GetDistanceAttenuation>;
template struct Emit<unsigned short (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetStaticAttenuation>;
#ifndef BETAVERSION
template bool BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#endif
#endif
