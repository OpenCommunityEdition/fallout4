// The inline functions and templates of headers that the original's compiler wrote out for NiShadeProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiShadeProperty;

#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiShadeProperty>::NiPointer<NiShadeProperty>();
template NiPointer<NiShadeProperty>::~NiPointer<NiShadeProperty>();
template NiPointer<NiShadeProperty> & NiPointer<NiShadeProperty>::operator=(NiShadeProperty *);
template NiShadeProperty * NiPointer<NiShadeProperty>::Acquire(NiShadeProperty *);
template void NiPointer<NiShadeProperty>::Release(NiShadeProperty *);
