// The inline functions and templates of headers that the original's compiler wrote out for OldScreenEffectControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) OldScreenEffectControl;

#include "bscore/bstimer.h"
#include "shared/misc/oldscreeneffectcontrol.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<float (*)(float, float), &fmod>;
