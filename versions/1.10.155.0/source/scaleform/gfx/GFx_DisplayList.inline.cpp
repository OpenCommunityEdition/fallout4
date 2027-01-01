// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayList; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASConstString; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASString; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharPosInfo; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) CharPosInfoFlags; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }

#include <new>
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::GFx::DisplayList::DepthToIndexContainer, int, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int)>(Scaleform::GFx::DisplayList::DepthToIndexContainer const &, int const &, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int));
template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int)>(Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy> const &, int const &, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::GFx::DisplayList::DepthToIndexContainer, int, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int)>(Scaleform::GFx::DisplayList::DepthToIndexContainer const &, unsigned __int64, unsigned __int64, int const &, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int)>(Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, int const &, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int));
template void Scaleform::Alg::Swap<unsigned int>(unsigned int &, unsigned int &);
template void Scaleform::Alg::Swap<Scaleform::GFx::DisplayList::DisplayEntry>(Scaleform::GFx::DisplayList::DisplayEntry &, Scaleform::GFx::DisplayList::DisplayEntry &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template struct Emit<void (Scaleform::GFx::DisplayList::DisplayEntry::*)(const Scaleform::GFx::DisplayList::DisplayEntry &), &Scaleform::GFx::DisplayList::DisplayEntry::operator=>;
template Scaleform::GFx::DisplayList::DepthToIndexMapElem & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::DisplayList::DepthToIndexMapElem const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::GFx::DisplayList::DisplayEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct Emit<Scaleform::GFx::DisplayList::DepthToIndexMapElem & (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)(unsigned __int64), &Scaleform::GFx::DisplayList::DepthToIndexContainer::operator[]>;
template struct Emit<const Scaleform::GFx::DisplayList::DepthToIndexMapElem & (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)(unsigned __int64) const, &Scaleform::GFx::DisplayList::DepthToIndexContainer::operator[]>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template struct Emit<void (Scaleform::GFx::DisplayList::DisplayEntry::*)(), &Scaleform::GFx::DisplayList::DisplayEntry::ClearMarkForRemove>;
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::Construct(void *, Scaleform::GFx::DisplayList::DepthToIndexMapElem const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::Construct(void *, Scaleform::GFx::DisplayList::DisplayEntry const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::CopyArrayBackward(Scaleform::GFx::DisplayList::DisplayEntry *, Scaleform::GFx::DisplayList::DisplayEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::CopyArrayForward(Scaleform::GFx::DisplayList::DisplayEntry *, Scaleform::GFx::DisplayList::DisplayEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::Destruct(Scaleform::GFx::DisplayList::DepthToIndexMapElem *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::Destruct(Scaleform::GFx::DisplayList::DisplayEntry *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::DestructArray(Scaleform::GFx::DisplayList::DepthToIndexMapElem *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::DestructArray(Scaleform::GFx::DisplayList::DisplayEntry *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<int (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::GetClipDepth>;
template struct Emit<int (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::GetDepth>;
template Scaleform::Render::FilterSet * Scaleform::Ptr<Scaleform::Render::FilterSet>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<unsigned __int64 (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)() const, &Scaleform::GFx::DisplayList::DepthToIndexContainer::GetSize>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::GFx::DisplayList::DisplayEntry const &);
template struct Emit<bool (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::IsInRenderTree>;
template struct Emit<bool (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::IsMarkedForRemove>;
template struct Emit<bool (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::IsMaskedTreeNode>;
template bool Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DepthToIndexMapElem>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::DisplayList::DisplayEntry>::IsMovable();
template struct Emit<void (Scaleform::GFx::DisplayList::DisplayEntry::*)(bool), &Scaleform::GFx::DisplayList::DisplayEntry::MarkForRemove>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &);
template void Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template struct Emit<void (Scaleform::GFx::DisplayList::DisplayEntry::*)(Scaleform::GFx::DisplayObjectBase *), &Scaleform::GFx::DisplayList::DisplayEntry::SetDisplayObject>;
template struct Emit<void (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)(unsigned __int64, int, unsigned int), &Scaleform::GFx::DisplayList::DepthToIndexContainer::SetElement>;
template struct Emit<void (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)(unsigned __int64), &Scaleform::GFx::DisplayList::DepthToIndexContainer::SetSize>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0, unsigned int a1) { ::new (p) Scaleform::GFx::DisplayList::DepthToIndexMapElem(a0, a1); }
void EmitCall2(void *p, const Scaleform::GFx::DisplayList::DisplayEntry & a0) { ::new (p) Scaleform::GFx::DisplayList::DisplayEntry(a0); }
void EmitCall3(void *p) { ::new (p) Scaleform::GFx::DisplayList::DisplayEntry(); }
void EmitCall4(Scaleform::GFx::DisplayList::DisplayEntry *p) { p->Scaleform::GFx::DisplayList::DisplayEntry::~DisplayEntry(); }
#pragma inline_depth()
