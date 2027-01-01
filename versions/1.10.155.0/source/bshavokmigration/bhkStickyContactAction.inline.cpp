// The inline functions and templates of headers that the original's compiler wrote out for bhkStickyContactAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkStickyContactAction;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// template NiPointer<StickyInitializationParam>::NiPointer();
#ifndef BETAVERSION
template NiPointer<StickyInitializationParam>::~NiPointer();
#endif
#ifndef BETAVERSION
template NiPointer<StickyInitializationParam> & NiPointer<StickyInitializationParam>::operator=(NiPointer<StickyInitializationParam> const &);
#endif
#ifndef BETAVERSION
template NiPointer<StickyInitializationParam> & NiPointer<StickyInitializationParam>::operator=(StickyInitializationParam *);
#endif
#ifndef BETAVERSION
template struct EmitConversion<NiPointer<StickyInitializationParam>, StickyInitializationParam *>;
#endif
#ifndef BETAVERSION
template StickyInitializationParam * NiPointer<StickyInitializationParam>::operator->() const;
#endif
#ifndef BETAVERSION
template StickyInitializationParam * NiPointer<StickyInitializationParam>::Acquire(StickyInitializationParam *);
#endif
#ifndef BETAVERSION
template void NiPointer<StickyInitializationParam>::Release(StickyInitializationParam *);
#endif
#endif
