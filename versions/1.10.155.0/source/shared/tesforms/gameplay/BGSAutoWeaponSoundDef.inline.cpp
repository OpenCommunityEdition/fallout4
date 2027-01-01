// The inline functions and templates of headers that the original's compiler wrote out for BGSAutoWeaponSoundDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) ID; }

#include "bsaudio/bsaudio.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"

template BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>();
template BSTSmallArray<BSAudioMonitor::Request, 3>::BSTSmallArray<BSAudioMonitor::Request, 3>();
template BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::~BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>();
template void BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
