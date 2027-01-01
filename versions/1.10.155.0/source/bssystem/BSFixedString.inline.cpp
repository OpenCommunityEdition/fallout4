// The inline functions and templates of headers that the original's compiler wrote out for BSFixedString.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<BSStringPool::Entry *>(BSStringPool::Entry *&, BSStringPool::Entry *&);
template BSStringPool::Entry *&& std::move<BSStringPool::Entry *&>(BSStringPool::Entry *&);
template BSAutoLockReadLockPolicy<BucketTable::AlignedLock>::BSAutoLockReadLockPolicy();
template BSAutoLockWriteLockPolicy<BucketTable::AlignedLock>::BSAutoLockWriteLockPolicy();
template BSAutoLockReadLockPolicy<BucketTable::AlignedLock>::~BSAutoLockReadLockPolicy();
template BSAutoLockWriteLockPolicy<BucketTable::AlignedLock>::~BSAutoLockWriteLockPolicy();
template struct Emit<int (*)(const wchar_t *, const wchar_t *), &BSstrcmp>;
template struct Emit<int (*)(const wchar_t *, const wchar_t *), &BSstricmp>;

#ifdef BETAVERSION
template BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::BSTArray();
template BSFixedStringCS & BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFixedStringW & BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSFixedStringW, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<unsigned int (*)(unsigned int *, unsigned int), &BSAtomicSubtract>;
#endif
