// The inline functions and templates of headers that the original's compiler wrote out for GFx_Sprite.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) FontHandle; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) TimelineSnapshot; } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) FontHandle; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Sprite; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) FontResource; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDataDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Bool3W; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) InteractiveObject; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayList; } }

#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_fontmanager.h"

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

template int const Scaleform::Alg::Clamp<int>(int, int, int);
template void Scaleform::FreeListElements<Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>, Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2>>(Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement> &, Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2> &);
template int Scaleform::GFx::G_Get3WayFlag<26>(unsigned long);
template int Scaleform::GFx::G_Get3WayFlag<28>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<26>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<28>(unsigned long);
template int const Scaleform::Alg::Max<int>(int, int);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH_POD(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::List();
template Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::ListAllocBase(void *);
template Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2>::ListAllocDH(void *);
template Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::Ptr(Scaleform::GFx::CharacterHandle *);
template Scaleform::Ptr<Scaleform::GFx::FontHandle>::Ptr(Scaleform::GFx::FontHandle &);
template Scaleform::Ptr<Scaleform::GFx::FontHandle>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr(Scaleform::GFx::MovieDef *);
template Scaleform::Ptr<Scaleform::GFx::TimelineDef>::Ptr(Scaleform::GFx::TimelineDef *);
template Scaleform::RefCountBase<Scaleform::Render::Text::FontHandle, 74>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::RefCountBaseStatImpl();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayDH_POD();
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::~ListAllocBase();
template Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2>::~ListAllocDH();
template Scaleform::Ptr<Scaleform::GFx::FontHandle>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::TimelineDef>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::Text::FontHandle, 74>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::~RefCountBaseStatImpl();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator delete(void *);
template Scaleform::Ptr<Scaleform::GFx::FontHandle> const & Scaleform::Ptr<Scaleform::GFx::FontHandle>::operator=(Scaleform::GFx::FontHandle &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontHandle>, Scaleform::GFx::FontHandle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::TimelineDef>, Scaleform::GFx::TimelineDef *>;
template Scaleform::GFx::FontHandle * Scaleform::Ptr<Scaleform::GFx::FontHandle>::operator->() const;
template void Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::TimelineSnapshot::SnapshotElement>::Destruct(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::DestructArray(Scaleform::GFx::TimelineSnapshot::SnapshotElement **, unsigned __int64);
template void Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::Free(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetFirst();
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetNext(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template struct Emit<Scaleform::Render::Rect<float> (Scaleform::GFx::SpriteDef::*)() const, &Scaleform::GFx::SpriteDef::GetScale9Grid>;
template bool Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::IsNull(Scaleform::GFx::TimelineSnapshot::SnapshotElement const *) const;
template void Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::freeMem();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(Scaleform::GFx::TimelineSnapshot::SnapshotElement *p) { p->Scaleform::GFx::TimelineSnapshot::SnapshotElement::~SnapshotElement(); }
#pragma inline_depth()
