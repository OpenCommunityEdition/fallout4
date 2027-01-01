// The inline functions and templates of headers that the original's compiler wrote out for BSLua.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSVM { class __declspec(dllexport) VMBase; }
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#endif

#ifdef BETAVERSION
template BSStaticStringT<2048>::BSStaticStringT();
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<unsigned char, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template FixedLengthMemoryManagementPol<char, 2048>::FixedLengthMemoryManagementPol();
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::~BSStringT();
template FixedLengthMemoryManagementPol<char, 2048>::~FixedLengthMemoryManagementPol();
template BSStaticStringT<2048> & BSStaticStringT<2048>::operator=(char const *);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol> & BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::operator<<(char const *);
template char const *const & BSTArrayConstIterator<char const *>::operator*() const;
template BSTArrayConstIterator<char const *> & BSTArrayConstIterator<char const *>::operator++();
template BSStaticStringT<2048> & BSStaticStringT<2048>::operator+=(char const *);
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol> & BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 2048>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 2048>::Deallocate(char *&);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<unsigned char, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned __int64 BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QString() const;
template bool BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template BSTArrayConstIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSScrapArrayAllocator>::end() const;
#endif
