// The inline functions and templates of headers that the original's compiler wrote out for NiTransformController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBlendAccumTransformInterpolator;
class __declspec(dllexport) NiTransformController;
class __declspec(dllexport) NiTransformInterpolator;
#ifdef BETAVERSION
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiQuatTransform;
#endif

#include <new>
#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (NiBlendAccumTransformInterpolator::AccumArrayItem::*)(), &NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) NiBlendAccumTransformInterpolator::AccumArrayItem(); }
#pragma inline_depth()
