// The inline functions and templates of headers that the original's compiler wrote out for GFx_Loader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }

#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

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
template Scaleform::Ptr<Scaleform::Log>::operator Scaleform::Log *() const;
template Scaleform::GFx::FileOpenerBase * Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::operator->() const;
template struct Emit<unsigned __int64 (Scaleform::String::DataDesc::*)() const, &Scaleform::String::DataDesc::GetSize>;
