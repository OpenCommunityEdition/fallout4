// The inline functions and templates of headers that the original's compiler wrote out for BSOverlayRenderInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "scaleform/kernel/sf_refcount.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// template Scaleform::Ptr<BSOverlayMenu>::Ptr();
#ifndef BETAVERSION
template struct EmitConversion<Scaleform::Ptr<BSOverlayMenu>, BSOverlayMenu *>;
#endif
#ifndef BETAVERSION
template BSOverlayMenu * Scaleform::Ptr<BSOverlayMenu>::operator->() const;
#endif
#endif
