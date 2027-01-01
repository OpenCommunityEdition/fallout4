// The inline functions and templates of headers that the original's compiler wrote out for WarningsOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<BSStringT<char, -1, ::DynamicMemoryManagementPol> const &>(unsigned int, unsigned int, BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template unsigned int const & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator[](unsigned int) const;
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template struct Emit<void (*)(unsigned int &, unsigned int, unsigned int), &BSWrap>;
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::SetAt(unsigned int, unsigned int const &);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::SetAt(unsigned int, BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
#endif
