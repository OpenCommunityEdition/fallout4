// The inline functions and templates of headers that the original's compiler wrote out for SF_Threads.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { struct __declspec(dllexport) AllocInfo; }
namespace Scaleform { class __declspec(dllexport) Memory; }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_allocinfo.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_threads.h"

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

template Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1>>::Array(Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1>> const &);
template Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1>>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::ArrayBase(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::ArrayBase();
template Scaleform::ArrayConstPolicy<0, 16, 1>::ArrayConstPolicy(Scaleform::ArrayConstPolicy<0, 16, 1> const &);
template Scaleform::ArrayConstPolicy<0, 16, 1>::ArrayConstPolicy();
template Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::ArrayData(Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>> const &);
template Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::ArrayDataBase(Scaleform::ArrayConstPolicy<0, 16, 1> const &);
template Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::ArrayDataBase();
template Scaleform::AtomicInt<long>::AtomicInt();
template Scaleform::AtomicValueBase<long>::AtomicValueBase();
template Scaleform::Ptr<Scaleform::Waitable::HandlerArray>::Ptr();
template Scaleform::RefCountBase<Scaleform::Waitable, 2>::RefCountBase();
template Scaleform::Array<Scaleform::Waitable::HandlerStruct, 2, Scaleform::ArrayConstPolicy<0, 16, 1>>::~Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::~ArrayDataBase();
template Scaleform::RefCountBase<Scaleform::Waitable, 2>::~RefCountBase();
template void * Scaleform::NewOverrideBase<2>::operator new(unsigned __int64);
template void Scaleform::NewOverrideBase<2>::operator delete(void *);
template struct Emit<bool (Scaleform::Waitable::HandlerStruct::*)(const Scaleform::Waitable::HandlerStruct &), &Scaleform::Waitable::HandlerStruct::operator==>;
template Scaleform::Waitable::HandlerStruct & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Waitable::HandlerArray>, Scaleform::Waitable::HandlerArray *>;
template Scaleform::Waitable::HandlerArray * Scaleform::Ptr<Scaleform::Waitable::HandlerArray>::operator->() const;
template long Scaleform::AtomicInt<long>::operator++(int);
template struct Emit<void (Scaleform::Waitable::HandlerArray::*)(), &Scaleform::Waitable::HandlerArray::AddRef>;
template void * Scaleform::AllocatorBaseGH<2>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::Append(Scaleform::Waitable::HandlerStruct const *const, unsigned __int64);
template struct Emit<void (Scaleform::Waitable::CallableHandlers::*)(), &Scaleform::Waitable::CallableHandlers::CallWaitHandlers>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::Construct(void *, Scaleform::Waitable::HandlerStruct const &);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::ConstructArray(void *, unsigned __int64, Scaleform::Waitable::HandlerStruct const *);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::CopyArrayForward(Scaleform::Waitable::HandlerStruct *, Scaleform::Waitable::HandlerStruct const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::Destruct(Scaleform::Waitable::HandlerStruct *);
template void Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::DestructArray(Scaleform::Waitable::HandlerStruct *, unsigned __int64);
template long Scaleform::AtomicInt<long>::ExchangeAdd_NoSync(long);
template long Scaleform::AtomicInt<long>::ExchangeAdd_Sync(long);
template long Scaleform::AtomicOps<long>::ExchangeAdd_Sync(long volatile *, long);
template long Scaleform::AtomicOpsRaw_DefImpl<Scaleform::AtomicOpsRaw_4ByteImpl>::ExchangeAdd_Sync(long volatile *, long);
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 16, 1>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 16, 1>::GetGranularity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 16, 1>::GetMinCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::IsMovable();
template bool Scaleform::ArrayConstPolicy<0, 16, 1>::NeverShrinking() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::PushBack(Scaleform::Waitable::HandlerStruct const &);
template void Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::PushBack(Scaleform::Waitable::HandlerStruct const &);
template void * Scaleform::AllocatorBaseGH<2>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct, Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, Scaleform::ArrayConstPolicy<0, 16, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayConstPolicy<0, 16, 1>::SetCapacity(unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Waitable::CallableHandlers(); }
void EmitCall2(void *p) { ::new (p) Scaleform::AtomicOpsRawBase::FullSync(); }
void EmitCall3(void *p) { ::new (p) Scaleform::Waitable::HandlerArray(); }
void EmitCall4(void *p, const Scaleform::Waitable::HandlerStruct & a0) { ::new (p) Scaleform::Waitable::HandlerStruct(a0); }
void EmitCall5(void *p) { ::new (p) Scaleform::Waitable::HandlerStruct(); }
void EmitCall6(void *p, Scaleform::Mutex * a0) { ::new (p) Scaleform::Mutex::Locker(a0); }
void EmitCall7(Scaleform::Mutex::Locker *p) { p->Scaleform::Mutex::Locker::~Locker(); }
#pragma inline_depth()
