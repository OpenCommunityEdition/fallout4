// The inline functions and templates of headers that the original's compiler wrote out for GFx_FilterDesc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { struct __declspec(dllexport) StreamContext; } }

#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

template Scaleform::Ptr<Scaleform::Render::Filter> const & Scaleform::Ptr<Scaleform::Render::Filter>::operator=<Scaleform::Render::ColorMatrixFilter>(Scaleform::Ptr<Scaleform::Render::ColorMatrixFilter> const &);
template Scaleform::Render::ColorMatrixFilter * Scaleform::Ptr<Scaleform::Render::ColorMatrixFilter>::operator->() const;
template Scaleform::Render::ColorMatrixFilter & Scaleform::Ptr<Scaleform::Render::ColorMatrixFilter>::operator*() const;
