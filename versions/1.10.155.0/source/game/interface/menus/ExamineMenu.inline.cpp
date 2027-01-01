// The inline functions and templates of headers that the original's compiler wrote out for ExamineMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ShowingFeaturedItemVaultBoyEvent;
class __declspec(dllexport) ExamineConfirmMenu;
class __declspec(dllexport) WorkbenchMenuBase;
class __declspec(dllexport) Inventory3DManager;
class __declspec(dllexport) BGSMessage;
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) ImageSpaceEffectTemporalAA;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bsshader/imagespaceeffecttemporalaa.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add<std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char>(std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char);
template unsigned int BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::Add<BGSComponent *, unsigned char>(BGSComponent *, unsigned char);
template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char>(BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char);
template unsigned int BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::Add<BGSInventoryItem *, int>(BGSInventoryItem *, int);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Add<TESBoundObject *, unsigned int>(TESBoundObject *, unsigned int);
template BSUIMessageData * BSBetaDyncast<BSUIMessageData *, IUIMessageData *>(IUIMessageData *);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char>(unsigned int, unsigned int, std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<TESBoundObject *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template void BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::ConstructItems<BGSComponent *, unsigned char>(unsigned int, unsigned int, BGSComponent *, unsigned char);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char>(unsigned int, unsigned int, BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char);
template void BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BGSInventoryItem *, int>(unsigned int, unsigned int, BGSInventoryItem *, int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator> &) const;
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned int>, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned int> const &);
template unsigned int Find<unsigned short, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &);
template BGSComponent * GetFormAsTypeChecked<BGSComponent>(TESForm *);
template void BSTGlobalEvent::Notify<ShowingFeaturedItemVaultBoyEvent>(ShowingFeaturedItemVaultBoyEvent const &);
template TESObjectARMO * BGSDefaultObject::QFormT<TESObjectARMO>() const;
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template BSTTuple<TESForm *, unsigned int> && std::move<BSTTuple<TESForm *, unsigned int> &>(BSTTuple<TESForm *, unsigned int> &);
template BSTArray<BGSComponent *, BSTArrayHeapAllocator>::BSTArray<BGSComponent *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::BSTArrayConstIterator(BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *const *);
template BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>::BSTArrayConstIterator(BSTTuple<BGSComponent *, unsigned char> const *);
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> const &);
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::BSTArrayIterator(BSTEventSink<ShowingFeaturedItemVaultBoyEvent> **);
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::BSTArrayIterator(BSTTuple<BGSComponent *, unsigned char> *);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> const &);
template BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>();
template BSTTuple<BGSComponent *, unsigned char>::BSTTuple(BGSComponent *const &, unsigned char const &);
template BSTTuple<BGSComponent *, unsigned char>::BSTTuple(BSTTuple<BGSComponent *, unsigned char> const &);
template BSTTuple<NiAVObject *, BGSKeyword const *>::BSTTuple<NiAVObject *, BGSKeyword const *>();
template BSTTuple<TESForm *, unsigned int>::BSTTuple(BSTTuple<TESForm *, unsigned int> &&);
template BSTTuple<TESForm *, unsigned int>::BSTTuple(BSTTuple<TESForm *, unsigned int> const &);
template BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>();
template BSTArray<BGSComponent *, BSTArrayHeapAllocator>::~BSTArray<BGSComponent *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::~BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>();
template BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>::~BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>();
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::~BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::~BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>();
template BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::~BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>();
template BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>();
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> const & BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator=(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> const &);
template bool BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>> const &) const;
template BSTTuple<BGSComponent *, unsigned char> & BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<TESBoundObject *, unsigned int> & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<TESForm *, unsigned int> & BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<TESForm *, unsigned int> const & BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template WorkbenchMenuBase::ModChoiceData const & BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *& BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::operator*() const;
template BSTTuple<BGSComponent *, unsigned char> & BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::operator*() const;
template TBO_InstanceData & BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> & BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> & BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::operator++();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<TESBoundObject *, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<TESForm *, unsigned int> &&);
template unsigned int BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BroadcastEvent();
template void BSTArray<BGSComponent *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::ClearValue();
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSComponent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>);
template LoadedInventoryModel const & BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::GetLast() const;
template bool BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template bool BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::Notify(ShowingFeaturedItemVaultBoyEvent const &);
template BSEventNotifyControl BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::ProcessEvent(BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> const &, BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::QAllocSize() const;
template MenuCursor & BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuCursor & BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstance();
template MenuCursor *& BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstancePtr();
template unsigned int BGSTypedKeywordValueArray<2>::QSize() const;
template void BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::end();
