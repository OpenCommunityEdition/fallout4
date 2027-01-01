// The inline functions and templates of headers that the original's compiler wrote out for GFx_Loader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) LogMessageId; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ParseControl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) State; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoaderImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceLib; } }
namespace Scaleform { class __declspec(dllexport) Log; }

#include <new>
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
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

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::Ptr(Scaleform::GFx::FileOpenerBase &);
template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::Ptr(Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> const &);
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::Ptr(Scaleform::GFx::ParseControl &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr(Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const &);
template Scaleform::RefCountBase<Scaleform::GFx::State, 2>::RefCountBase();
template Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::~Ptr();
template Scaleform::Ptr<Scaleform::Log>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::State, 2>::~RefCountBase();
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::GFx::ResourceWeakLib *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>, Scaleform::GFx::FileOpenerBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Log>, Scaleform::Log *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ParseControl>, Scaleform::GFx::ParseControl *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>, Scaleform::GFx::ZlibSupportBase *>;
template Scaleform::GFx::FileOpenerBase * Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::operator->() const;
template struct Emit<unsigned __int64 (*)(), &Scaleform::String::DataDesc::GetLengthFlagBit>;
template struct Emit<unsigned __int64 (Scaleform::String::DataDesc::*)() const, &Scaleform::String::DataDesc::GetSize>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, const Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> & a1, const Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> & a2) { ::new (p) Scaleform::GFx::Loader::LoaderConfig(a0, a1, a2); }
#pragma inline_depth()
