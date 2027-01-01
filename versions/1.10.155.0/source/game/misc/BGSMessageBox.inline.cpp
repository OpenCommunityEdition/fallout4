// The inline functions and templates of headers that the original's compiler wrote out for BGSMessageBox.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSCoreMessage { struct __declspec(dllexport) Event; }

#include <windows.h>
#include "bscore/bscoremessage.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoreutils_win32.inl"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
template struct Emit<int (*)(HWND__ *, const char *, const char *, unsigned int), &BSMessageBox>;
