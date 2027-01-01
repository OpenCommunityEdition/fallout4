// The inline functions and templates of headers that the original's compiler wrote out for NiBSplineColorInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBSplineColorInterpolator;

#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiBSplineData> & NiPointer<NiBSplineData>::operator=(NiBSplineData *);
template NiBSplineData * NiPointer<NiBSplineData>::operator->() const;
template NiBSplineData * NiPointer<NiBSplineData>::Acquire(NiBSplineData *);
template void NiPointer<NiBSplineData>::Release(NiBSplineData *);
