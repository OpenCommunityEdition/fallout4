// The inline functions and templates of headers that the original's compiler wrote out for BSVM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSVM { class __declspec(dllexport) VMBase; }
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#endif

#ifdef BETAVERSION
template char *& BSTArray<char *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<char, BSScrapArrayAllocator>::Add(char const &);
template unsigned int BSTArray<unsigned char, BSTArrayHeapAllocator>::Add(unsigned char &&);
template unsigned int BSTArray<unsigned char, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<char *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
