// The inline functions and templates of headers that the original's compiler wrote out for BSExceptionHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSCoreUtils { struct __declspec(dllexport) StackTrace; }
class __declspec(dllexport) BSExceptionHandler;
#endif

#ifdef BETAVERSION
#include "bscore/bscoreutils.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoreutils_win32.inl"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template BSTEventSink<UnknownMemory::UnknownMemoryEvent>::BSTEventSink();
#ifndef BETAVERSION
template BSTEventSink<UnknownMemory::UnknownMemoryEvent>::~BSTEventSink();
#endif
template struct Emit<void (*)(BSCoreUtils::StackTrace &, unsigned int, bool), &BSCaptureStackBackTrace>;
#endif
