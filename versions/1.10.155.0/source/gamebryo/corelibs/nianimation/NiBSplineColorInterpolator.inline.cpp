// The inline functions and templates of headers that the original's compiler wrote out for NiBSplineColorInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBSplineColorInterpolator;

#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiBSplineData> & NiPointer<NiBSplineData>::operator=(NiBSplineData *);
template struct EmitConversion<NiPointer<NiBSplineBasisData>, NiBSplineBasisData *>;
template struct EmitConversion<NiPointer<NiBSplineData>, NiBSplineData *>;
template NiBSplineData * NiPointer<NiBSplineData>::operator->() const;
template NiBSplineData * NiPointer<NiBSplineData>::Acquire(NiBSplineData *);
template void NiPointer<NiBSplineData>::Release(NiBSplineData *);
