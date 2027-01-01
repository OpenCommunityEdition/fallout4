// The inline functions and templates of headers that the original's compiler wrote out for FileFinder_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <windows.h>
#include "bscore/win32/bscoreutils_win32.inl"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void * (*)(const char *, _WIN32_FIND_DATAA *), &BSFindFirstFile>;
