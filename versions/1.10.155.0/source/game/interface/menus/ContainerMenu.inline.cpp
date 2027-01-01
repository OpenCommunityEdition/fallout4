// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) OpenContainerMenuMessage;
class __declspec(dllexport) ContainerMenu;
class __declspec(dllexport) ContainerMenuBase;
class __declspec(dllexport) TESObjectCONT;

#include <memory>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenu.h"
#include "game/interface/menus/containermenu.local.h"
#include "game/interface/menus/containermenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template OpenContainerMenuMessage * BSBetaDyncast<OpenContainerMenuMessage *, IUIMessageData *>(IUIMessageData *);
template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::ConstructItems<InventoryUserUIInterfaceEntry const &>(unsigned int, unsigned int, InventoryUserUIInterfaceEntry const &);
template void BGSInventoryList::ForEach<nsContainerMenu::BatteryCollector>(nsContainerMenu::BatteryCollector &) const;
template void TESObjectREFR::ForEachInventoryItem<nsContainerMenu::BatteryCollector>(nsContainerMenu::BatteryCollector &, bool) const;
template bool IsInArray<TESQuest *, ArrayEqualFunctor<TESQuest *, TESQuest *>, BSScrapArrayAllocator, TESQuest *>(BSTArray<TESQuest *, BSScrapArrayAllocator> const &, TESQuest *const &, ArrayEqualFunctor<TESQuest *, TESQuest *> const &);
template bool IsInArray<TESQuest *, BSScrapArrayAllocator, TESQuest *>(BSTArray<TESQuest *, BSScrapArrayAllocator> const &, TESQuest *const &);
template void BSTGlobalEvent::Notify<OpenContainerMenuEventData>(OpenContainerMenuEventData const &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[48]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[48]);
template BSScrapArray<InventoryUserUIInterfaceEntry>::BSScrapArray();
template BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<OpenContainerMenuEventData> *>::BSTArrayConstIterator(BSTEventSink<OpenContainerMenuEventData> *const *);
template BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::BSTArrayConstIterator(nsContainerMenu::BatteryCollector::Data const *);
template BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::BSTArrayConstIterator(BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data> const &);
template BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *>::BSTArrayIterator(BSTEventSink<OpenContainerMenuEventData> **);
template BSTArrayIterator<nsContainerMenu::BatteryCollector::Data>::BSTArrayIterator(nsContainerMenu::BatteryCollector::Data *);
template TMenuFactory<ContainerMenu, g_pContainerMenuNameA>::TMenuFactory(void (*)());
template BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<OpenContainerMenuEventData> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *>::~BSTArrayIterator();
template BSTArrayIterator<nsContainerMenu::BatteryCollector::Data>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<OpenContainerMenuEventData> *>::operator!=(BSTArrayConstIterator<BSTEventSink<OpenContainerMenuEventData> *> const &) const;
template bool BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::operator!=(BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data> const &) const;
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template InventoryUserUIInterfaceEntry & BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::operator[](unsigned int);
template nsContainerMenu::BatteryCollector::Data const & BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::operator*() const;
template BSTEventSink<OpenContainerMenuEventData> *& BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *> & BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *>::operator++();
template BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data> & BSTArrayConstIterator<nsContainerMenu::BatteryCollector::Data>::operator--();
template unsigned int BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Add(InventoryUserUIInterfaceEntry const &);
template unsigned int BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool);
template IMenu * TMenuFactory<ContainerMenu, g_pContainerMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::InsertUninitialized(unsigned int);
template void BSTEventSource<OpenContainerMenuEventData>::Notify(OpenContainerMenuEventData const &);
template BSTArrayIterator<nsContainerMenu::BatteryCollector::Data> BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<nsContainerMenu::BatteryCollector::Data> BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>::REnd();
template BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *> BSTArray<BSTEventSink<OpenContainerMenuEventData> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTEventSink<OpenContainerMenuEventData> *> BSTArray<BSTEventSink<OpenContainerMenuEventData> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template OpenContainerMenuMessage const & mustDerefHelper::mustDerefT<OpenContainerMenuMessage>(OpenContainerMenuMessage const *, char const *);
#endif
