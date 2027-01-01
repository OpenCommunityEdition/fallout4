// The inline functions and templates of headers that the original's compiler wrote out for hkbAttributeModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (hkbGeneratorOutput::Track::*)(int, const float &), &hkbGeneratorOutput::Track::setDataReal>;
