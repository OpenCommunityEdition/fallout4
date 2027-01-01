// The inline functions and templates of headers that the original's compiler wrote out for NiBlendAccumTransformInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBlendAccumTransformInterpolator;
class __declspec(dllexport) NiQuaternion;

#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (NiBlendAccumTransformInterpolator::AccumArrayItem::*)(NiStream &), &NiBlendAccumTransformInterpolator::AccumArrayItem::LoadBinary>;
template struct Emit<void (NiBlendAccumTransformInterpolator::AccumArrayItem::*)(NiStream &), &NiBlendAccumTransformInterpolator::AccumArrayItem::SaveBinary>;
