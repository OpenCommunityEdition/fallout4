// The inline functions and templates of headers that the original's compiler wrote out for NiFloatInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiFloatData;
class __declspec(dllexport) NiFloatInterpolator;
class __declspec(dllexport) NiInterpolator;

#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiFloatData> & NiPointer<NiFloatData>::operator=(NiFloatData *);
template NiPointer<NiFloatData>::operator NiFloatData *() const;
