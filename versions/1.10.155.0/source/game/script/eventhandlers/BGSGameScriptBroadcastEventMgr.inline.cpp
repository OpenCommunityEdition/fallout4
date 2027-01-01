// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptBroadcastEventMgr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) AutoMultiDispatchCallback; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bssystem/bstsmartpointer.h"

template bool BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>::operator==<BSScript::Object, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const *);
template BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>();
template bool BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSScript::IStackCallbackFunctor * BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
