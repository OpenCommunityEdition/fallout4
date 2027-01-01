// The inline functions and templates of headers that the original's compiler wrote out for hkbReferencePoseGeneratorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (hkbGeneratorOutput::Track::*)(const hkQsTransformf *, int), &hkbGeneratorOutput::Track::setDataQsTransform>;
