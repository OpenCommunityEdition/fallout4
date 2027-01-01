// The inline functions and templates of headers that the original's compiler wrote out for NiColorInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColorData;
class __declspec(dllexport) NiColorInterpolator;

#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiColorData> & NiPointer<NiColorData>::operator=(NiColorData *);
template struct EmitConversion<NiPointer<NiColorData>, NiColorData *>;
