// The inline functions and templates of headers that the original's compiler wrote out for HUDRadiationModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"

template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template unsigned int FindFirstGreaterEqualSorted<float, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> const &, float const &);
template void QuickSort<float, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> &);
template BSStaticStringT<22>::BSStaticStringT<22>();
template BSStringT<char, 22, FixedLengthMemoryManagementPol>::BSStringT<char, 22, FixedLengthMemoryManagementPol>();
template BSTArray<float, BSTSmallArrayHeapAllocator<104>>::BSTArray<float, BSTSmallArrayHeapAllocator<104>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<104> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<128> *);
template BSTOptional<unsigned int>::BSTOptional(unsigned int const &);
template BSTOptional<float>::BSTOptional(float const &);
template BSTSmallArray<float, 26>::BSTSmallArray<float, 26>();
template BSTSmallArrayHeapAllocator<104>::BSTSmallArrayHeapAllocator<104>();
template BSTValueEvent<unsigned int>::BSTValueEvent(unsigned int const &);
template BSTValueEvent<unsigned int>::BSTValueEvent<unsigned int>();
template BSTValueEvent<float>::BSTValueEvent(float const &);
template BSTValueEvent<float>::BSTValueEvent<float>();
template FixedLengthMemoryManagementPol<char, 22>::FixedLengthMemoryManagementPol<char, 22>();
template BSStringT<char, 22, FixedLengthMemoryManagementPol>::~BSStringT<char, 22, FixedLengthMemoryManagementPol>();
template BSTArray<float, BSTSmallArrayHeapAllocator<104>>::~BSTArray<float, BSTSmallArrayHeapAllocator<104>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>();
template FixedLengthMemoryManagementPol<char, 22>::~FixedLengthMemoryManagementPol<char, 22>();
template float & BSTArray<float, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int);
template float const & BSTArray<float, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int) const;
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Add(float const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<104>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<128>::Allocate(unsigned int, unsigned int);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 22>::Allocate(unsigned __int64, char *&);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Clear(bool);
template void BSStringT<char, 22, FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<104>::Deallocate();
template void FixedLengthMemoryManagementPol<char, 22>::Deallocate(char *&);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::DestructItems(unsigned int, unsigned int);
template void BSStringT<char, 22, FixedLengthMemoryManagementPol>::Init();
template bool BSTOptional<float>::IsEqualValue(float const &) const;
template unsigned int BSTSmallArrayHeapAllocator<104>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<128>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<104>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<128>::QBuffer() const;
template unsigned __int64 BSStringT<char, 22, FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 22, FixedLengthMemoryManagementPol>::QString() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<104>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<128>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template int BSStringT<char, 22, FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 22, FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 22, FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 22, FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template bool BSTOptional<float>::SetValueIfDifferent(float const &);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Swap(unsigned int, unsigned int);
template int BSStringT<char, 22, FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
