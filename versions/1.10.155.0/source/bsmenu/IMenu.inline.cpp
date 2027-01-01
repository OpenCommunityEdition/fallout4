// The inline functions and templates of headers that the original's compiler wrote out for IMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMenu;
class __declspec(dllexport) IDEvent;

#include "bscore/bstscattertable.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/imenu.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#endif

template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::Ptr(Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> const &);

#ifdef BETAVERSION
template Scaleform::GFx::MovieImpl const & mustDerefHelper::mustDerefT<Scaleform::GFx::MovieImpl>(Scaleform::GFx::MovieImpl const *, char const *);
#endif
