// The inline functions and templates of headers that the original's compiler wrote out for BSExceptionHandler_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSExceptionHandler;
namespace BSCoreMessage { struct __declspec(dllexport) Event; }
#endif

#ifdef BETAVERSION
#include <windows.h>
#include "bscore/bscoremessage.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bssystem/bsfixedstring.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<unsigned long (*)(HINSTANCE__ *, char *, unsigned int), &BSGetModuleFileName>;
#endif
