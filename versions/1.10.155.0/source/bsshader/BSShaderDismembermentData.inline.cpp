// The inline functions and templates of headers that the original's compiler wrote out for BSShaderDismembermentData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSDismember { class __declspec(dllexport) BSShaderDismembermentExtraData; }

#include "bscore/bstarray.h"
#include "bsshader/bsshaderdismembermentdata.h"

template void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::ConstructItems<BSDismember::Blade const &>(unsigned int, unsigned int, BSDismember::Blade const &);
template BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>();
template BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::~BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>();
template BSDismember::Blade & BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::Add(BSDismember::Blade const &);
template unsigned int BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
