// The inline functions and templates of headers that the original's compiler wrote out for BSResourceCacheDrive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) CacheEvent; }
namespace BSResource { class __declspec(dllexport) Location; }
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) AsyncStream; }

#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourcecachedrive.local.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &);
template void ArrayQuickSortRecursive<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSResource::CacheDrive::Task::OpSortFunctor, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSResource::CacheDrive::Task::OpSortFunctor const &, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const &);
template void QuickSort<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSResource::CacheDrive::Task::OpSortFunctor, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSResource::CacheDrive::Task::OpSortFunctor const &);
template BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSResource::CacheEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::CacheEvent> *const *);
template BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::CacheEvent> **);
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTEventSource<BSResource::CacheEvent>::BSTEventSource();
template BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSResource::CacheEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::CacheDrive::Impl *);
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::CacheDrive::Op *);
template bool BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSTEventSink<BSResource::CacheEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::CacheEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSResource::CacheDrive::Impl * BSTSmartPointer<BSResource::CacheDrive::Impl, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSResource::CacheDrive::Op * BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTEventSink<BSResource::CacheEvent> *& BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *>::operator*() const;
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSResource::CacheDrive::Impl * BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Impl>::Acquire(BSResource::CacheDrive::Impl *);
template unsigned int BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<void * (*)(_SECURITY_ATTRIBUTES *, int, int, const char *), &BSCreateEvent>;
template struct Emit<void * (*)(_SECURITY_ATTRIBUTES *, int, const char *), &BSCreateMutex>;
template struct Emit<void * (*)(unsigned long, int, const char *), &BSOpenEvent>;
template struct Emit<void * (*)(unsigned long, int, const char *), &BSOpenMutex>;
template struct Emit<void (BSResource::CacheDrive::Task::*)(), &BSResource::CacheDrive::Task::Cancel>;
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSResource::CacheEvent>::Notify(BSResource::CacheEvent const &);
template struct Emit<unsigned int (BSResource::CacheDrive::Task::*)() const, &BSResource::CacheDrive::Task::QMaxBufferSize>;
template struct Emit<const BSFixedString & (BSResource::CacheDrive::Op::*)() const, &BSResource::CacheDrive::Op::QPath>;
template void BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Impl>::Release(BSResource::CacheDrive::Impl *);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, 8>::Swap(BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> *, BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *> BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::CacheEvent> *> BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSResource::CacheDrive::Task const *) const;
template bool BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSResource::CacheDrive::Task const *) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(BSResource::CacheDrive::Task *p) { p->BSResource::CacheDrive::Task::~Task(); }
#pragma inline_depth()
