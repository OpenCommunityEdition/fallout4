// The inline functions and templates of headers that the original's compiler wrote out for BSAudio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSAudioMonitor { class __declspec(dllexport) Receiver; }

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiolistener.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const NiPoint3 & (BSAudioListener::*)() const, &BSAudioListener::GetPosition>;
