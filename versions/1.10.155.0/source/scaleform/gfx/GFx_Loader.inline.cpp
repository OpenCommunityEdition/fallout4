// The inline functions and templates of headers that the original's compiler wrote out for GFx_Loader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }

#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::Ptr(Scaleform::GFx::FileOpenerBase &);
template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::Ptr(Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> const &);
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::Ptr(Scaleform::GFx::ParseControl &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr(Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const &);
template Scaleform::RefCountBase<Scaleform::GFx::State, 2>::RefCountBase<Scaleform::GFx::State, 2>();
template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::~Ptr<Scaleform::GFx::FileOpenerBase>();
template Scaleform::Ptr<Scaleform::Log>::~Ptr<Scaleform::Log>();
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::~Ptr<Scaleform::GFx::ParseControl>();
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::~Ptr<Scaleform::GFx::ZlibSupportBase>();
template Scaleform::RefCountBase<Scaleform::GFx::State, 2>::~RefCountBase<Scaleform::GFx::State, 2>();
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::GFx::ResourceWeakLib *);
template Scaleform::GFx::FileOpenerBase * Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::operator->() const;
