// The inline functions and templates of headers that the original's compiler wrote out for UI.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BlurEvent;
class __declspec(dllexport) MenuModeChangeEvent;
class __declspec(dllexport) MenuOpenCloseEvent;
class __declspec(dllexport) UI;
class __declspec(dllexport) IMenu;

#include <memory>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/ui.local.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/kernel/sf_refcount.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSScrapArray<Scaleform::Ptr<IMenu>>::BSScrapArray(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &);
template BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::BSTArray(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &);
template Scaleform::Ptr<IMenu>::Ptr(Scaleform::Ptr<IMenu> &);
template void BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::ConstructItems<Scaleform::Ptr<IMenu> const &>(unsigned int, unsigned int, Scaleform::Ptr<IMenu> const &);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::ConstructItems<Scaleform::Ptr<IMenu> const &>(unsigned int, unsigned int, Scaleform::Ptr<IMenu> const &);
template unsigned int Find<Scaleform::Ptr<IMenu>, ArrayEqualFunctor<Scaleform::Ptr<IMenu>, Scaleform::Ptr<IMenu>>, BSTArrayHeapAllocator, Scaleform::Ptr<IMenu>>(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &, Scaleform::Ptr<IMenu> const &, unsigned int, ArrayEqualFunctor<Scaleform::Ptr<IMenu>, Scaleform::Ptr<IMenu>> const &);
template unsigned int FindFirstGreaterThanSorted<Scaleform::Ptr<IMenu>, int (Scaleform::Ptr<IMenu> const &, Scaleform::Ptr<IMenu> const &), BSTArrayHeapAllocator, Scaleform::Ptr<IMenu>>(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &, Scaleform::Ptr<IMenu> const &, int (&)(Scaleform::Ptr<IMenu> const &, Scaleform::Ptr<IMenu> const &));
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::ForEach<SetCaptureThreadIDFunc>(SetCaptureThreadIDFunc &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::ForEach<CloseAllMenusFunctor>(CloseAllMenusFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<CloseAllMenusFunctor>(CloseAllMenusFunctor &) const;
template bool IsInArray<Scaleform::Ptr<IMenu>, ArrayEqualFunctor<Scaleform::Ptr<IMenu>, Scaleform::Ptr<IMenu>>, BSTArrayHeapAllocator, Scaleform::Ptr<IMenu>>(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &, Scaleform::Ptr<IMenu> const &, ArrayEqualFunctor<Scaleform::Ptr<IMenu>, Scaleform::Ptr<IMenu>> const &);
template bool IsInArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator, Scaleform::Ptr<IMenu>>(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> const &, Scaleform::Ptr<IMenu> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, UIMenuEntry const &)>(void (&)(BSFixedString const &, UIMenuEntry const &), bool);
template void BSTGlobalEvent::Notify<BlurEvent>(BlurEvent const &);
template void BSTGlobalEvent::Notify<UIAdvanceMenusFunctionCompleteEvent>(UIAdvanceMenusFunctionCompleteEvent const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, UIMenuEntry const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<BSTEventSink<MenuModeChangeEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<MenuOpenCloseEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BlurEvent> *>::BSTArrayConstIterator(BSTEventSink<BlurEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::BSTArrayConstIterator(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MenuModeChangeEvent> *>::BSTArrayConstIterator(BSTEventSink<MenuModeChangeEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<MenuModeCounterChangedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MenuOpenCloseEvent> *>::BSTArrayConstIterator(BSTEventSink<MenuOpenCloseEvent> *const *);
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::BSTArrayConstIterator(Scaleform::Ptr<IMenu> const *);
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::BSTArrayConstIterator(BSTArrayConstIterator<Scaleform::Ptr<IMenu>> const &);
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::BSTArrayConstIterator(std::unique_ptr<UIMessage, std::default_delete<UIMessage>> const *);
template BSTArrayIterator<BSTEventSink<BlurEvent> *>::BSTArrayIterator(BSTEventSink<BlurEvent> **);
template BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::BSTArrayIterator(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> **);
template BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *>::BSTArrayIterator(BSTEventSink<MenuModeChangeEvent> **);
template BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::BSTArrayIterator(BSTEventSink<MenuModeCounterChangedEvent> **);
template BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *>::BSTArrayIterator(BSTEventSink<MenuOpenCloseEvent> **);
template BSTArrayIterator<Scaleform::Ptr<IMenu>>::BSTArrayIterator(Scaleform::Ptr<IMenu> *);
template BSTArrayIterator<Scaleform::Ptr<IMenu>>::BSTArrayIterator(BSTArrayIterator<Scaleform::Ptr<IMenu>> const &);
template BSTArrayIterator<Scaleform::Ptr<IMenu>>::BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::BSTArrayIterator(std::unique_ptr<UIMessage, std::default_delete<UIMessage>> *);
template BSTDefaultScatterTable<BSFixedString, UIMenuEntry>::BSTDefaultScatterTable();
template BSTEventSource<MenuModeChangeEvent>::BSTEventSource();
template BSTEventSource<MenuModeCounterChangedEvent>::BSTEventSource();
template BSTEventSource<MenuOpenCloseEvent>::BSTEventSource();
template BSTEventSource<TutorialEvent>::BSTEventSource();
template BSTHashMap<BSFixedString, UIMenuEntry, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<UI, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<UI>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, 64>::BSTSmallArray();
template Scaleform::Ptr<IMenu>::Ptr(Scaleform::Ptr<IMenu> const &);
template Scaleform::Ptr<IMenu>::Ptr(IMenu *);
template Scaleform::Ptr<IMenu>::Ptr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTArray<BSTEventSink<MenuModeChangeEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<MenuOpenCloseEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BlurEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<MenuModeChangeEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<MenuOpenCloseEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BlurEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<Scaleform::Ptr<IMenu>>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::~BSTArrayIterator();
template BSTDefaultScatterTable<BSFixedString, UIMenuEntry>::~BSTDefaultScatterTable();
template BSTEventSource<MenuModeChangeEvent>::~BSTEventSource();
template BSTEventSource<MenuModeCounterChangedEvent>::~BSTEventSource();
template BSTEventSource<MenuOpenCloseEvent>::~BSTEventSource();
template BSTEventSource<TutorialEvent>::~BSTEventSource();
template BSTHashMap<BSFixedString, UIMenuEntry, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, UIMenuEntry>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<UI, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<UI>::~BSTSingletonSDMOpStaticBuffer();
template Scaleform::Ptr<IMenu>::~Ptr();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> const & BSTArrayIterator<Scaleform::Ptr<IMenu>>::operator=(BSTArrayIterator<Scaleform::Ptr<IMenu>> const &);
template Scaleform::Ptr<IMenu> const & Scaleform::Ptr<IMenu>::operator=(IMenu &);
template Scaleform::Ptr<IMenu> const & Scaleform::Ptr<IMenu>::operator=(Scaleform::Ptr<IMenu> const &);
template Scaleform::Ptr<IMenu> const & Scaleform::Ptr<IMenu>::operator=(IMenu *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(UIMenuEntry const &);
template bool Scaleform::Ptr<IMenu>::operator==(Scaleform::Ptr<IMenu> const &) const;
template bool Scaleform::Ptr<IMenu>::operator==(IMenu *) const;
template bool BSTArrayConstIterator<BSTEventSink<BlurEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BlurEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MenuModeChangeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MenuModeChangeEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MenuModeCounterChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MenuOpenCloseEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MenuOpenCloseEvent> *> const &) const;
template bool BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::operator!=(BSTArrayConstIterator<Scaleform::Ptr<IMenu>> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> const &) const;
template bool Scaleform::Ptr<IMenu>::operator!=(Scaleform::Ptr<IMenu> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template Scaleform::Ptr<IMenu> & BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::operator[](unsigned int);
template Scaleform::Ptr<IMenu> const & BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<Scaleform::Ptr<IMenu>, IMenu *>;
template Scaleform::Ptr<IMenu> const * BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::operator->() const;
template IMenu * Scaleform::Ptr<IMenu>::operator->() const;
template Scaleform::Ptr<IMenu> const & BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::operator*() const;
template BSTEventSink<BlurEvent> *& BSTArrayIterator<BSTEventSink<BlurEvent> *>::operator*() const;
template BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *& BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::operator*() const;
template BSTEventSink<MenuModeChangeEvent> *& BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *>::operator*() const;
template BSTEventSink<MenuModeCounterChangedEvent> *& BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::operator*() const;
template BSTEventSink<MenuOpenCloseEvent> *& BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *>::operator*() const;
template Scaleform::Ptr<IMenu> & BSTArrayIterator<Scaleform::Ptr<IMenu>>::operator*() const;
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>> & BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator*() const;
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>> & BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::operator++();
template BSTArrayIterator<BSTEventSink<BlurEvent> *> & BSTArrayIterator<BSTEventSink<BlurEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> & BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *> & BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *> & BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *> & BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *>::operator++();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> & BSTArrayIterator<Scaleform::Ptr<IMenu>>::operator++();
template BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> & BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>> & BSTArrayConstIterator<Scaleform::Ptr<IMenu>>::operator--();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> & BSTArrayIterator<Scaleform::Ptr<IMenu>>::operator--();
template bool ArrayEqualFunctor<Scaleform::Ptr<IMenu>, Scaleform::Ptr<IMenu>>::operator()(Scaleform::Ptr<IMenu> const &, Scaleform::Ptr<IMenu> const &) const;
template unsigned int BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::Add(Scaleform::Ptr<IMenu> const &);
template unsigned int BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Add(Scaleform::Ptr<IMenu> const &);
template unsigned int BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTEventSink<MenuModeChangeEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MenuOpenCloseEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template UIMessageQueue * BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template unsigned int BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<Scaleform::Ptr<IMenu>>);
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSFixedString>);
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *);
template IMenu * Scaleform::Ptr<IMenu>::GetPtr() const;
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<UIMessageQueue, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::InitSDM();
template bool BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Insert(unsigned int, Scaleform::Ptr<IMenu> const &);
template bool BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, UIMenuEntry const &);
template void BSTEventSource<BlurEvent>::Notify(BlurEvent const &);
template void BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::Notify(UIAdvanceMenusFunctionCompleteEvent const &);
template void BSTEventSource<MenuModeChangeEvent>::Notify(MenuModeChangeEvent const &);
template void BSTEventSource<MenuModeCounterChangedEvent>::Notify(MenuModeCounterChangedEvent const &);
template void BSTEventSource<MenuOpenCloseEvent>::Notify(MenuOpenCloseEvent const &);
template void * BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::QBuffer();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, UIMenuEntry>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template UIMenuEntry const & BSTScatterTableDefaultKVStorage<BSFixedString, UIMenuEntry>::QValue() const;
template UIMenuEntry const & BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::REnd();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Scaleform::Ptr<IMenu>>);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSFixedString>);
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<Scaleform::Ptr<IMenu>>);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::SetAt(BSFixedString const &, UIMenuEntry const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, UIMenuEntry const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<Scaleform::Ptr<IMenu>, 8>::Swap(Scaleform::Ptr<IMenu> *, Scaleform::Ptr<IMenu> *);
template BSTArrayIterator<BSTEventSink<BlurEvent> *> BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *> BSTArray<BSTEventSink<MenuModeChangeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *> BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *> BSTArray<BSTEventSink<MenuOpenCloseEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::begin();
template BSTArrayIterator<BSTEventSink<BlurEvent> *> BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MenuModeChangeEvent> *> BSTArray<BSTEventSink<MenuModeChangeEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MenuModeCounterChangedEvent> *> BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MenuOpenCloseEvent> *> BSTArray<BSTEventSink<MenuOpenCloseEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<Scaleform::Ptr<IMenu>> BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::end();

#ifdef BETAVERSION
template IMenu & mustDerefHelper::mustDerefT<IMenu>(IMenu *, char const *);
template BSTArray<BSTEventSink<DebugOverlayUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<DebugOverlayUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::BSTArrayIterator(BSTEventSink<DebugOverlayUpdateEvent> **);
template BSTEventSource<DebugOverlayUpdateEvent>::BSTEventSource();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<BSTEventSink<DebugOverlayUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DebugOverlayUpdateEvent> *> const &) const;
template BSTEventSink<DebugOverlayUpdateEvent> *& BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *> & BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *>::operator++();
template void BSTArray<BSTEventSink<DebugOverlayUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, UIMenuEntry &) const;
template void BSTEventSource<DebugOverlayUpdateEvent>::Notify(DebugOverlayUpdateEvent const &);
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, UIMenuEntry, BSTDefaultScatterTable<BSFixedString, UIMenuEntry>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *> BSTArray<BSTEventSink<DebugOverlayUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DebugOverlayUpdateEvent> *> BSTArray<BSTEventSink<DebugOverlayUpdateEvent> *, BSTArrayHeapAllocator>::end();
#endif
