// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffectRainSplash.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/imagespaceeffectrainsplash.h"

template BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> & BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(unsigned int);
