// The inline functions and templates of headers that the original's compiler wrote out for BSOverlayRenderInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSOverlayMenuData;
#endif

#ifdef BETAVERSION
#include "bsmenu/bsoverlayrenderinfo.h"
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
template Scaleform::Ptr<BSOverlayMenu>::Ptr();
template Scaleform::Ptr<BSOverlayMenu>::~Ptr();
template Scaleform::Ptr<BSOverlayMenu> const & Scaleform::Ptr<BSOverlayMenu>::operator=(Scaleform::Ptr<BSOverlayMenu> const &);
template struct EmitConversion<Scaleform::Ptr<BSOverlayMenu>, BSOverlayMenu *>;
template BSOverlayMenu * Scaleform::Ptr<BSOverlayMenu>::operator->() const;
#endif
