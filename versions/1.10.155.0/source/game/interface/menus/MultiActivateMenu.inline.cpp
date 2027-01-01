// The inline functions and templates of headers that the original's compiler wrote out for MultiActivateMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActivateChoiceListener;
class __declspec(dllexport) CompanionListener;
class __declspec(dllexport) IMultiActivateUser;
class __declspec(dllexport) MultiActivateUseRolloverEvent;
class __declspec(dllexport) CursorMoveEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/activatechoicelistener.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/movement/playercontrols.h"
#include "game/gameenums.h"
#include "game/interface/companionlistener.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/uiutils.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"

template BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ActivateChoiceListener *);
template BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CompanionListener *);
template bool BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::operator==<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<ActivateChoiceListener *>(ActivateChoiceListener *);
template unsigned int BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<CompanionListener *>(CompanionListener *);
template void BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::ConstructItems<MultiActivateManager::ButtonInfo const &>(unsigned int, unsigned int, MultiActivateManager::ButtonInfo const &);
template void BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<ActivateChoiceListener *>(unsigned int, unsigned int, ActivateChoiceListener *);
template void BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<CompanionListener *>(unsigned int, unsigned int, CompanionListener *);
template void BSTGlobalEvent::Notify<MultiActivateUseRolloverEvent>(MultiActivateUseRolloverEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CompanionMenuEnabled>>(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<CompanionMenuEnabled>>(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::BSTArray();
template BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::BSTArrayConstIterator(BSTEventSink<MultiActivateUseRolloverEvent> *const *);
template BSTArrayConstIterator<MultiActivateManager::ButtonInfo>::BSTArrayConstIterator(MultiActivateManager::ButtonInfo const *);
template BSTArrayConstIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::BSTArrayIterator(BSTEventSink<MultiActivateUseRolloverEvent> **);
template BSTArrayIterator<MultiActivateManager::ButtonInfo>::BSTArrayIterator(MultiActivateManager::ButtonInfo *);
template BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::BSTEventSink();
template BSTOptional<MultiActivateRolloverMode>::BSTOptional(MultiActivateRolloverMode const &);
template BSTSingletonSDM<MultiActivateManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager, BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MultiActivateManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4>::BSTSmallArray();
template BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IMultiActivateUser *);
template BSTValueEvent<MultiActivateRolloverMode>::BSTValueEvent(MultiActivateRolloverMode const &);
template BSTValueEvent<MultiActivateRolloverMode>::BSTValueEvent();
template BSTValueEventSource<CompanionMenuEnabled>::BSTValueEventSource(bool const &);
template BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource();
template TMenuFactory<MultiActivateMenu, g_pMultiActivateMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<MultiActivateManager::ButtonInfo>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<MultiActivateManager::ButtonInfo>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTEventSink<PickRefUpdateEvent>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~BSTEventSink();
template BSTSingletonSDM<MultiActivateManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager, BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MultiActivateManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4>::~BSTSmallArray();
template BSTValueEvent<MultiActivateRolloverMode>::~BSTValueEvent();
template BSTValueEventSource<CompanionMenuEnabled>::~BSTValueEventSource();
template BSTValueEventSource<MultiActivateUseRolloverEvent>::~BSTValueEventSource();
template bool BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::operator==(IMultiActivateUser const *) const;
template bool BSTArrayConstIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MultiActivateUseRolloverEvent> *> const &) const;
template bool BSTArrayConstIterator<MultiActivateManager::ButtonInfo>::operator!=(BSTArrayConstIterator<MultiActivateManager::ButtonInfo> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::operator!=(IMultiActivateUser const *) const;
template MultiActivateManager::ButtonInfo const & BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::operator[](unsigned int) const;
template IMultiActivateUser * BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MultiActivateManager::ButtonInfo const & BSTArrayConstIterator<MultiActivateManager::ButtonInfo>::operator*() const;
template BSTEventSink<MultiActivateUseRolloverEvent> *& BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::operator*() const;
template MultiActivateManager::ButtonInfo & BSTArrayIterator<MultiActivateManager::ButtonInfo>::operator*() const;
template BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<MultiActivateManager::ButtonInfo> & BSTArrayConstIterator<MultiActivateManager::ButtonInfo>::operator++();
template BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *> & BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *>::operator++();
template BSTArrayIterator<MultiActivateManager::ButtonInfo> & BSTArrayIterator<MultiActivateManager::ButtonInfo>::operator++();
template BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template ActivateChoiceListener * BSTSmartPointerIntrusiveRefCount<ActivateChoiceListener>::Acquire(ActivateChoiceListener *);
template CompanionListener * BSTSmartPointerIntrusiveRefCount<CompanionListener>::Acquire(CompanionListener *);
template unsigned int BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::Add(MultiActivateManager::ButtonInfo const &);
template unsigned int BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<MultiActivateUseRolloverEvent>::BroadcastEvent();
template void BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTValueEventSource<CompanionMenuEnabled>::ClearValue();
template void BSTValueEventSource<MultiActivateUseRolloverEvent>::ClearValue();
template IMenu * TMenuFactory<MultiActivateMenu, g_pMultiActivateMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTEventSource<MultiActivateUseRolloverEvent>::Notify(MultiActivateUseRolloverEvent const &);
template BSEventNotifyControl BSTValueEventSource<CompanionMenuEnabled>::ProcessEvent(BSTValueRequestEvent<CompanionMenuEnabled> const &, BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled>> *);
template BSEventNotifyControl BSTValueEventSource<MultiActivateUseRolloverEvent>::ProcessEvent(BSTValueRequestEvent<MultiActivateUseRolloverEvent> const &, BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template unsigned int BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::QAllocSize() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::QInitialized();
template void BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> *);
template void BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::SetAllocSize(unsigned int);
template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::SetSize(unsigned int);
template void BSTValueEventSource<MultiActivateUseRolloverEvent>::SetValue(MultiActivateRolloverMode const &);
template void BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> *);
template void BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *> BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<MultiActivateManager::ButtonInfo> BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayConstIterator<MultiActivateManager::ButtonInfo> BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::begin() const;
template BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MultiActivateUseRolloverEvent> *> BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<MultiActivateManager::ButtonInfo> BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::end();
template BSTArrayConstIterator<MultiActivateManager::ButtonInfo> BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::end() const;
template BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<IMultiActivateUser, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>::CopyTo<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>(BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>> &) const;
#endif
