// The inline functions and templates of headers that the original's compiler wrote out for BGSMessageHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) BSUtilities;
namespace BSCoreMessage { struct __declspec(dllexport) Event; }
#endif

#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsutilities.h"
#include "bssystem/bssystemfile.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
template struct Emit<void (*)(const char *), &BSOutputDebugString>;
template struct Emit<int (*)(char *, const char *, char *), &BSvsprintf>;
#endif
