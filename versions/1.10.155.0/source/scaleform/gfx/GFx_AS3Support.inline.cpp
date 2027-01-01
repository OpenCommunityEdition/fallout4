// The inline functions and templates of headers that the original's compiler wrote out for GFx_AS3Support.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASSupport; } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) AbcDataBuffer; } } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) AvmMovieClip; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MemoryContext; } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) MemoryContextImpl; } } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) AvmBitmap; } } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) ShapeObject; } } }
namespace Scaleform { class __declspec(dllexport) StringDH; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) AS3Support; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadProcess; } }

#include <new>
#include "scaleform/gfx/as3/as3_abcdatabuffer.h"
#include "scaleform/gfx/as3/as3_avmbitmap.h"
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/as3/as3_avmsprite.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/gfx_as3support.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memoryheap.h"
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

template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr(Scaleform::Ptr<Scaleform::GFx::ASIMEManager> &);
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr(Scaleform::GFx::ASIMEManager &);
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::Ptr(Scaleform::GFx::ASMovieRootBase &);
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASStringManager>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::Ptr(Scaleform::GFx::AS3::AbcDataBuffer &);
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MemoryContext, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::RefCountBaseStatImpl();
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASStringManager>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MemoryContext, 2>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::~RefCountBaseStatImpl();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 324>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 327>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 328>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 513>::operator new(unsigned __int64);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::operator delete(void *);
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector> const & Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::operator=(Scaleform::GFx::AS3::ASRefCountCollector &);
template Scaleform::Ptr<Scaleform::GFx::ASStringManager> const & Scaleform::Ptr<Scaleform::GFx::ASStringManager>::operator=(Scaleform::GFx::ASStringManager &);
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> const & Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::operator=(Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> const &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>, Scaleform::GFx::AS3::AbcDataBuffer *>;
template Scaleform::GFx::AS3::AbcDataBuffer * Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::operator->() const;

#ifndef SF_BUILD_SHIPPING
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::~Ptr();
template Scaleform::GFx::ASIMEManager * Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::operator->() const;
template struct Emit<unsigned int (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetASInitActionTagsNum>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::IncASInitActionTagsNum>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::AS3::MemoryContextImpl::HeapLimit(); }
void EmitCall2(Scaleform::MemoryHeap::LimitHandler *p) { p->Scaleform::MemoryHeap::LimitHandler::~LimitHandler(); }
#pragma inline_depth()
