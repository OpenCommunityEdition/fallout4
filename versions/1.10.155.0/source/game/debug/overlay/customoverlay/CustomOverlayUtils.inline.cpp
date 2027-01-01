// The inline functions and templates of headers that the original's compiler wrote out for CustomOverlayUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <functional>
#include <xtr1common>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::ConstructItems<BSFixedStringCS const &>(unsigned int, unsigned int, BSFixedStringCS const &);
template BSScrapArray<BSFixedStringCS>::BSScrapArray<BSFixedStringCS>();
template BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::BSTArray<BSFixedStringCS, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSFixedStringCS>::BSTArrayConstIterator(BSFixedStringCS const *);
template BSTArrayIterator<BSFixedStringCS>::BSTArrayIterator(BSFixedStringCS *);
template BSTArrayConstIterator<BSFixedStringCS>::~BSTArrayConstIterator<BSFixedStringCS>();
template BSTArrayIterator<BSFixedStringCS>::~BSTArrayIterator<BSFixedStringCS>();
template bool BSTArrayConstIterator<BSFixedStringCS>::operator!=(BSTArrayConstIterator<BSFixedStringCS> const &) const;
template BSFixedStringCS & BSTArrayIterator<BSFixedStringCS>::operator*() const;
template BSTArrayIterator<BSFixedStringCS> & BSTArrayIterator<BSFixedStringCS>::operator++();
template bool std::_Func_class<bool, BSFixedString const &, BSFixedStringCS &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSFixedString const &, BSFixedStringCS &) const;
template unsigned int BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::Add(BSFixedStringCS const &);
template BSTArrayIterator<BSFixedStringCS> BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSFixedStringCS> BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::end();
#endif
