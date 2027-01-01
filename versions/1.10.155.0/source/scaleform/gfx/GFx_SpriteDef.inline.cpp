// The inline functions and templates of headers that the original's compiler wrote out for GFx_SpriteDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { struct __declspec(dllexport) StreamContext; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) TimelineSnapshot; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadProcess; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) SpriteDef; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) CharPosInfoFlags; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharPosInfo; } }

#include <new>
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/render/render_filters.h"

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

template Scaleform::Ptr<Scaleform::Render::FilterSet>::Ptr(Scaleform::Ptr<Scaleform::Render::FilterSet> &);
template bool Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef>(Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef const &) const;
template bool Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String>(Scaleform::String const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF::operator()<Scaleform::String>(Scaleform::String const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::CalcHash<Scaleform::String>(Scaleform::String const &);
template bool Scaleform::GFx::G_IsFlagSet<131072>(unsigned long);
template void Scaleform::GFx::G_SetFlag<131072>(unsigned long &, bool);
template Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor> const * Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::GetAlt<Scaleform::String>(Scaleform::String const &) const;
template bool Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::GetAlt<Scaleform::String>(Scaleform::String const &, unsigned int *) const;
template void Scaleform::HashSet<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::Set<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef>(Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef const &);
template void Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::Set<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef>(void *, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef const &);
template unsigned __int64 Scaleform::Alg::UpperBound<Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(int, Scaleform::GFx::TimelineSnapshot::SnapshotElement const *)>(Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy> const &, int const &, int (*)(int, Scaleform::GFx::TimelineSnapshot::SnapshotElement const *));
template unsigned __int64 Scaleform::Alg::UpperBoundSliced<Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(int, Scaleform::GFx::TimelineSnapshot::SnapshotElement const *)>(Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, int const &, int (*)(int, Scaleform::GFx::TimelineSnapshot::SnapshotElement const *));
template __int64 Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::findIndexAlt<Scaleform::String>(Scaleform::String const &) const;
template __int64 Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::findIndexCore<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef>(Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef const &, unsigned __int64) const;
template __int64 Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::findIndexCore<Scaleform::String>(Scaleform::String const &, unsigned __int64) const;
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 264, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 264, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
template Scaleform::GFx::TimelineDef::Frame & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::TimelineDef::Frame const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::GFx::TimelineSnapshot::SnapshotElement *& Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::TimelineSnapshot::SnapshotElement *const & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeRef, Scaleform::String const &>;
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::Alloc();
template struct Emit<void (Scaleform::GFx::TimelineSnapshot::SourceTags::*)(Scaleform::GFx::GFxPlaceObjectBase *), &Scaleform::GFx::TimelineSnapshot::SourceTags::Assign>;
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::TimelineSnapshot::SnapshotElement>::Construct(void *);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::Construct(void *, Scaleform::GFx::TimelineSnapshot::SnapshotElement *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::CopyArrayBackward(Scaleform::GFx::TimelineSnapshot::SnapshotElement **, Scaleform::GFx::TimelineSnapshot::SnapshotElement *const *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::CopyArrayForward(Scaleform::GFx::TimelineSnapshot::SnapshotElement **, Scaleform::GFx::TimelineSnapshot::SnapshotElement *const *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::Destruct(Scaleform::GFx::TimelineSnapshot::SnapshotElement **);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::GFx::TimelineSnapshot::SnapshotElement const * Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetNext(Scaleform::GFx::TimelineSnapshot::SnapshotElement const *);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<bool (Scaleform::GFx::TimelineSnapshot::SourceTags::*)(), &Scaleform::GFx::TimelineSnapshot::SourceTags::HasMainTag>;
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::GFx::TimelineSnapshot::SnapshotElement *const &);
template bool Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::IsEmpty() const;
template bool Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::IsLast(Scaleform::GFx::TimelineSnapshot::SnapshotElement const *) const;
template bool Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::IsMovable();
template void Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::PushBack(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template void Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::Remove(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 264>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::Set(Scaleform::String const &, unsigned int const &);
template struct Emit<void (Scaleform::GFx::TimelineSnapshot::SourceTags::*)(Scaleform::GFx::GFxPlaceObjectBase *), &Scaleform::GFx::TimelineSnapshot::SourceTags::Union>;
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::allocate();

#ifndef SF_BUILD_SHIPPING
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::TimelineIODef *), &Scaleform::GFx::LoadProcess::EnterSpriteDef>;
template struct Emit<const char * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetFileURL>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::LeaveSpriteDef>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::TimelineSnapshot::SnapshotElement(); }
void EmitCall2(void *p) { ::new (p) Scaleform::GFx::TimelineSnapshot::SourceTags(); }
#pragma inline_depth()
