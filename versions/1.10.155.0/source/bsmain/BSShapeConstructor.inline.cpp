// The inline functions and templates of headers that the original's compiler wrote out for BSShapeConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add<float, float, float>(float, float, float);
template unsigned int BSTArray<unsigned char, BSScrapArrayAllocator>::Add<bool>(bool);
template void AllocateSufficient<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::ConstructItems<NiColorA const &>(unsigned int, unsigned int, NiColorA const &);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<float, float, float>(unsigned int, unsigned int, float, float, float);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructItems<bool>(unsigned int, unsigned int, bool);
template unsigned char & BSTArray<unsigned char, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<NiColorA, BSScrapArrayAllocator>::Add(NiColorA const &);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add(NiPoint3 &&);
template unsigned int BSTArray<NiColorA, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTArray<unsigned char, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<unsigned char, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSScrapArrayAllocator>::end();
