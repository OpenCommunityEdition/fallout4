// The inline functions and templates of headers that the original's compiler wrote out for BSOverlayManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSGUIOverlay;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/bsoverlaymanager.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
template bool BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSGUIOverlay *>, BSTArrayHeapAllocator, BSGUIOverlay *>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSGUIOverlay *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSGUIOverlay *> const &);
template unsigned int Find<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, OverlayMatchFunctor, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, OverlayMatchFunctor const &);
template unsigned int Find<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSGUIOverlay *>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSGUIOverlay *const &);
template unsigned int Find<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool IsInArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool IsInArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, OverlayMatchFunctor, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, OverlayMatchFunctor const &);
template bool IsInArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayConstIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator();
template BSTSingletonSDM<BSOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSOverlayManager, BSTSingletonSDMOpStaticBuffer<BSOverlayManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSOverlayManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSingletonSDM<BSOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSOverlayManager, BSTSingletonSDMOpStaticBuffer<BSOverlayManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSOverlayManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArrayConstIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator==(BSTArrayConstIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator--();
template bool ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSGUIOverlay *>::operator()(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, BSGUIOverlay *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template BSGUIOverlay * BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>::Create(BSFixedString const &);
template void BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template IBSTCreator<BSGUIOverlay> const * BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template void BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::REnd();
template void BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
#endif
