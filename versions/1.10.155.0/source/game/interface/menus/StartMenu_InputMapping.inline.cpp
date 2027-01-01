// The inline functions and templates of headers that the original's compiler wrote out for StartMenu_InputMapping.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ControlsRemappedEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsdevices/controlmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> const *, unsigned int, BSFixedString const &, BSFixedString &) const;
template void BSTGlobalEvent::Notify<ControlsRemappedEvent>(ControlsRemappedEvent const &);
template int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *, unsigned int, BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArrayConstIterator<BSTEventSink<ControlsRemappedEvent> *>::BSTArrayConstIterator(BSTEventSink<ControlsRemappedEvent> *const *);
template BSTArrayConstIterator<ControlMap::UserEventMapping>::BSTArrayConstIterator(ControlMap::UserEventMapping const *);
template BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *>::BSTArrayIterator(BSTEventSink<ControlsRemappedEvent> **);
template BSTArrayIterator<ControlMap::UserEventMapping>::BSTArrayIterator(ControlMap::UserEventMapping *);
template BSTScatterTable<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<BSFixedString, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template Scaleform::Ptr<Scaleform::GFx::Movie>::Ptr();
template BSTArrayConstIterator<BSTEventSink<ControlsRemappedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ControlMap::UserEventMapping>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<ControlMap::UserEventMapping>::~BSTArrayIterator();
template Scaleform::Ptr<Scaleform::GFx::Movie> const & Scaleform::Ptr<Scaleform::GFx::Movie>::operator=(Scaleform::GFx::Movie *);
template bool BSTArrayConstIterator<BSTEventSink<ControlsRemappedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ControlsRemappedEvent> *> const &) const;
template bool BSTArrayConstIterator<ControlMap::UserEventMapping>::operator!=(BSTArrayConstIterator<ControlMap::UserEventMapping> const &) const;
template bool Scaleform::Ptr<Scaleform::GFx::Movie>::operator!=(Scaleform::GFx::Movie *) const;
template BSTEventSink<ControlsRemappedEvent> *& BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *>::operator*() const;
template ControlMap::UserEventMapping & BSTArrayIterator<ControlMap::UserEventMapping>::operator*() const;
template BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *> & BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *>::operator++();
template BSTArrayIterator<ControlMap::UserEventMapping> & BSTArrayIterator<ControlMap::UserEventMapping>::operator++();
template bool BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElementUnique(BSFixedString const &);
template void BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(BSFixedString const &, BSFixedString &) const;
template bool BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template void BSTEventSource<ControlsRemappedEvent>::Notify(ControlsRemappedEvent const &);
template struct Emit<int (ControlMap::UserEventMapping::*)() const, &ControlMap::UserEventMapping::QInputKey>;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(BSFixedString const &, BSFixedString const &);
template BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *> BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ControlMap::UserEventMapping> BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ControlsRemappedEvent> *> BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<ControlMap::UserEventMapping> BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::end();
