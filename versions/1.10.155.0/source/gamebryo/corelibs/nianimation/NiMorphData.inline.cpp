// The inline functions and templates of headers that the original's compiler wrote out for NiMorphData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMorphData;

#include "gamebryo/corelibs/nianimation/nimorphdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<NiPoint3 (NiMorphData::MorphTarget::*)(unsigned int) const, &NiMorphData::MorphTarget::GetTargetVert>;
template struct Emit<NiPoint3 * (NiMorphData::MorphTarget::*)() const, &NiMorphData::MorphTarget::GetTargetVerts>;
