// The inline functions and templates of headers that the original's compiler wrote out for NiBSplineInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBSplineInterpolator;

#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiBSplineBasisData>::NiPointer(NiBSplineBasisData *);
template NiPointer<NiBSplineData>::NiPointer(NiBSplineData *);
template NiPointer<NiBSplineBasisData>::~NiPointer<NiBSplineBasisData>();
template NiPointer<NiBSplineData>::~NiPointer<NiBSplineData>();
template NiPointer<NiBSplineBasisData> & NiPointer<NiBSplineBasisData>::operator=(NiBSplineBasisData *);
template NiPointer<NiBSplineData> & NiPointer<NiBSplineData>::operator=(NiPointer<NiBSplineData> const &);
template bool NiPointer<NiBSplineData>::operator==(NiBSplineData *) const;
template NiBSplineBasisData * NiPointer<NiBSplineBasisData>::operator->() const;
template NiBSplineBasisData * NiPointer<NiBSplineBasisData>::Acquire(NiBSplineBasisData *);
template void NiPointer<NiBSplineBasisData>::Release(NiBSplineBasisData *);
