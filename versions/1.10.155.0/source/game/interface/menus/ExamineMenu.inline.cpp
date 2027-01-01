// The inline functions and templates of headers that the original's compiler wrote out for ExamineMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ShowingFeaturedItemVaultBoyEvent;
namespace InventoryInterface { class __declspec(dllexport) Handle; }
class __declspec(dllexport) ExamineConfirmMenu;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) Inventory3DManager;
class __declspec(dllexport) WorkbenchMenuBase;
class __declspec(dllexport) BGSMessage;
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) ImageSpaceEffectTemporalAA;

#include <memory>
#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsvirtualkeyboarddevice.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/imagespaceeffecttemporalaa.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/examinemenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "game/interface/pipboymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template std::default_delete<BSGFxShaderFXTarget>::default_delete(std::default_delete<ExamineMenu::FXExamineMenu> const &, void **);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator=<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>>(std::unique_ptr<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>> &&);
template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add<std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char>(std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char);
template unsigned int BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::Add<BGSComponent *, unsigned char>(BGSComponent *, unsigned char);
template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char>(BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char);
template unsigned int BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::Add<BGSInventoryItem *, int>(BGSInventoryItem *, int);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<ExamineMenu::FXExamineMenu::FXExamineSubMenu *>(ExamineMenu::FXExamineMenu::FXExamineSubMenu *);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Add<TESBoundObject *, unsigned int>(TESBoundObject *, unsigned int);
template BSUIMessageData * BSBetaDyncast<BSUIMessageData *, IUIMessageData *>(IUIMessageData *);
template ExamineMenu::FXExamineMenu * BSBetaDyncast<ExamineMenu::FXExamineMenu *, BSGFxShaderFXTarget *>(BSGFxShaderFXTarget *);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char>(unsigned int, unsigned int, std::nullptr_t, BGSMod::Attachment::Mod *, unsigned char);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<TESBoundObject *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template void BSTArray<BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> const &>(unsigned int, unsigned int, BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> const &);
template void BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::ConstructItems<BGSComponent *, unsigned char>(unsigned int, unsigned int, BGSComponent *, unsigned char);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char>(unsigned int, unsigned int, BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char);
template void BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BGSInventoryItem *, int>(unsigned int, unsigned int, BGSInventoryItem *, int);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<ExamineMenu::FXExamineMenu::FXExamineSubMenu *>(unsigned int, unsigned int, ExamineMenu::FXExamineMenu::FXExamineSubMenu *);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator> &) const;
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned int>, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned int> const &);
template unsigned int Find<unsigned short, BSTSmallArrayHeapAllocator<8>, unsigned int>(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>> const &, unsigned int const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<MiscItemFinder>(MiscItemFinder &) const;
template void BGSInventoryList::ForEach<MiscItemFinder>(MiscItemFinder &) const;
template void TESObjectREFR::ForEachInventoryItem<MiscItemFinder>(MiscItemFinder &, bool) const;
template void BGSTypedFormValuePair::ForEachPair<ExamineMenu::ComponentBuilderFunctor>(ExamineMenu::ComponentBuilderFunctor const &, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> const *);
template BGSComponent * GetFormAsTypeChecked<BGSComponent>(TESForm *);
template void BSTGlobalEvent::Notify<ShowingFeaturedItemVaultBoyEvent>(ShowingFeaturedItemVaultBoyEvent const &);
template TESObjectARMO * BGSDefaultObject::QFormT<TESObjectARMO>() const;
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template std::default_delete<ExamineMenu::FXExamineMenu> && std::forward<std::default_delete<ExamineMenu::FXExamineMenu>>(std::default_delete<ExamineMenu::FXExamineMenu> &);
template BSTTuple<TESForm *, unsigned int> && std::move<BSTTuple<TESForm *, unsigned int> &>(BSTTuple<TESForm *, unsigned int> &);
template BSTArray<BGSComponent *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::BSTArrayConstIterator(BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *const *);
template BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>::BSTArrayConstIterator(BSTTuple<BGSComponent *, unsigned char> const *);
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> const &);
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::BSTArrayIterator(BSTEventSink<ShowingFeaturedItemVaultBoyEvent> **);
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::BSTArrayIterator(BSTTuple<BGSComponent *, unsigned char> *);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> const &);
template BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::BSTEventSink();
template BSTTuple<BGSComponent *, unsigned char>::BSTTuple(BGSComponent *const &, unsigned char const &);
template BSTTuple<BGSComponent *, unsigned char>::BSTTuple(BSTTuple<BGSComponent *, unsigned char> const &);
template BSTTuple<NiAVObject *, BGSKeyword const *>::BSTTuple();
template BSTTuple<TESForm *, unsigned int>::BSTTuple(BSTTuple<TESForm *, unsigned int> &&);
template BSTTuple<TESForm *, unsigned int>::BSTTuple(BSTTuple<TESForm *, unsigned int> const &);
template BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>::BSTTuple(BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> const &);
template BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>::BSTTuple();
template BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSource();
template TMenuFactory<ExamineMenu, g_pExamineMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>, 1>::_Unique_ptr_base(ExamineMenu::FXExamineMenu *);
template std::default_delete<ExamineMenu::FXExamineMenu>::default_delete();
template std::unique_ptr<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>>::unique_ptr(ExamineMenu::FXExamineMenu *);
template BSTArray<BGSComponent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSComponent *, unsigned char>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::~BSTEventSink();
template BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSource();
template std::unique_ptr<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>>::~unique_ptr();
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
template TBO_InstanceData & BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> & BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> & BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>>::operator++();
template void std::default_delete<ExamineMenu::FXExamineMenu>::operator()(ExamineMenu::FXExamineMenu *) const;
template struct Emit<BSContainer::ForEachResult (ExamineMenu::ComponentBuilderFunctor::*)(TESForm *, unsigned int) const, &ExamineMenu::ComponentBuilderFunctor::operator()>;
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<TESBoundObject *, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<TESForm *, unsigned int> &&);
template unsigned int BSTArray<BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>::Add(BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> const &);
template unsigned int BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSStringT<char, -1, ::DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BroadcastEvent();
template void BSTArray<BGSComponent *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::ClearValue();
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IMenu * TMenuFactory<ExamineMenu, g_pExamineMenuNameA>::CreateMenu(UIMessage const &);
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
template MenuCursor & BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuCursor & BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstance();
template MenuCursor *& BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstancePtr();
template unsigned int BGSTypedKeywordValueArray<2>::QSize() const;
template void BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (ExamineMenu::ComponentBuilderFunctor::*)(TESObjectMISC *), &ExamineMenu::ComponentBuilderFunctor::ResetItems>;
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> *);
template void std::unique_ptr<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>>::_Delete();
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *> BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<BGSComponent *, unsigned char>> BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator>::end();
template std::default_delete<ExamineMenu::FXExamineMenu> & std::_Unique_ptr_base<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>, 1>::get_deleter();
template ExamineMenu::FXExamineMenu * std::unique_ptr<ExamineMenu::FXExamineMenu, std::default_delete<ExamineMenu::FXExamineMenu>>::release();

#ifdef BETAVERSION
template ExamineMenu & mustDerefHelper::mustDerefT<ExamineMenu>(ExamineMenu *, char const *);
template ExamineMenu::FXExamineMenu & mustDerefHelper::mustDerefT<ExamineMenu::FXExamineMenu>(ExamineMenu::FXExamineMenu *, char const *);
#ifndef BETAVERSION
template BSTArrayIterator<IBSTextWidget *>::BSTArrayIterator(IBSTextWidget **);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<IBSTextWidget *>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template IBSTextWidget *& BSTArrayIterator<IBSTextWidget *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<IBSTextWidget *> & BSTArrayIterator<IBSTextWidget *>::operator++();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<IBSTextWidget *> BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<IBSTextWidget *> BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::end();
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) ExamineMenu::ComponentBuilderFunctor(); }
void EmitCall2(void *p) { ::new (p) ExamineMenu::PropertyModInfo(); }
void EmitCall3(void *p, const char * a0) { ::new (p) BGSInventoryItem::WriteTextExtra(a0); }
void EmitCall4(void *p) { ::new (p) BSVirtualKeyboardDevice::kbInfo(); }
void EmitCall5(Scaleform::GFx::Value::ObjectInterface::ArrVisitor *p) { p->Scaleform::GFx::Value::ObjectInterface::ArrVisitor::~ArrVisitor(); }
#pragma inline_depth()
