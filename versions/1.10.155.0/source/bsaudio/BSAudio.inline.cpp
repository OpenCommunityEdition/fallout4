// The inline functions and templates of headers that the original's compiler wrote out for BSAudio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSAudioMonitor { class __declspec(dllexport) Receiver; }
class __declspec(dllexport) BSAudioListener;

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiolistener.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<const NiPoint3 & (BSAudioListener::*)() const, &BSAudioListener::GetPosition>;
#endif
