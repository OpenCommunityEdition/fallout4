// The inline functions and templates of headers that the original's compiler wrote out for BSNullImplGameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsaudio/bsgamesound.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetPaused>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetPlaying>;
