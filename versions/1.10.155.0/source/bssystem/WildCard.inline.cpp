// The inline functions and templates of headers that the original's compiler wrote out for WildCard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/win32/bscoreutils_win32.inl"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template char const *const & BSTArray<char const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct Emit<int (*)(char *, unsigned __int64, const char *, const char *, const char *, const char *), &BSmakepath>;
