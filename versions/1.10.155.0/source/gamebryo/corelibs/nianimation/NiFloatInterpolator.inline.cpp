// The inline functions and templates of headers that the original's compiler wrote out for NiFloatInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiFloatData;
class __declspec(dllexport) NiFloatInterpolator;
class __declspec(dllexport) NiInterpolator;

#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiFloatData> & NiPointer<NiFloatData>::operator=(NiFloatData *);
template struct EmitConversion<NiPointer<NiFloatData>, NiFloatData *>;
