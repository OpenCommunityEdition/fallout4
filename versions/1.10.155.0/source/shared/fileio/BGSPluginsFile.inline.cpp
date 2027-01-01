// The inline functions and templates of headers that the original's compiler wrote out for BGSPluginsFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) TESFile;
class __declspec(dllexport) BSUtilities;

#include <stdio.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "shared/fileio/tesfile.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int AddUnique<BSFixedString, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, BSFixedString const &);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template unsigned int Find<BSFixedString, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &);
template BSTArrayConstIterator<TESFile *>::BSTArrayConstIterator(TESFile *const *);
template SettingT<INISettingCollection>::SettingT(char const *, char const *);
template BSTArrayConstIterator<TESFile *>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<TESFile *>::operator!=(BSTArrayConstIterator<TESFile *> const &) const;
template BSFixedString const & BSTArray<BSFixedString, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESFile *const & BSTArrayConstIterator<TESFile *>::operator*() const;
template BSTArrayConstIterator<TESFile *> & BSTArrayConstIterator<TESFile *>::operator++();
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<int (*)(_iobuf **, const char *, const char *), &BSfopen>;
template struct Emit<int (*)(char *, unsigned __int64, const char *, char *), &BSvsprintf>;
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayConstIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::end() const;
