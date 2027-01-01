// The inline functions and templates of headers that the original's compiler wrote out for NiBoolInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBoolData;
class __declspec(dllexport) NiBoolKey;
class __declspec(dllexport) NiBoolInterpolator;

#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiBoolData> & NiPointer<NiBoolData>::operator=(NiBoolData *);
template struct EmitConversion<NiPointer<NiBoolData>, NiBoolData *>;
