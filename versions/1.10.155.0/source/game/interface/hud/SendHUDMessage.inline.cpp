// The inline functions and templates of headers that the original's compiler wrote out for SendHUDMessage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DisplayFatigueWarningEvent;
class __declspec(dllexport) HUDData;
class __declspec(dllexport) HUDDataBase;
struct __declspec(dllexport) HUDPerkVaultBoyData;
class __declspec(dllexport) PlayerSetWeaponStateEvent;
class __declspec(dllexport) PlayerWeaponReloadEvent;
class __declspec(dllexport) HUDModeType;
class __declspec(dllexport) NiCamera;
class __declspec(dllexport) PlayerCharacter;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/character/bgsbasealias.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(HUDData *, std::default_delete<HUDData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<HUDData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<HUDData, std::default_delete<HUDData>> &&, void **);
template void UIMessageQueue::AddMessage<HUDData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<HUDData, std::default_delete<HUDData>> &);
template std::unique_ptr<HUDData, std::default_delete<HUDData>> UIMessageDataFactory::CreateT<HUDData>();
template void BSTGlobalEvent::Notify<ClearHUDMessagesEvent>(ClearHUDMessagesEvent const &);
template void BSTGlobalEvent::Notify<HUDNotificationEvent>(HUDNotificationEvent const &);
template void BSTGlobalEvent::Notify<HUDPerkVaultBoyData>(HUDPerkVaultBoyData const &);
template void BSTGlobalEvent::Notify<ShowHUDMessageEvent>(ShowHUDMessageEvent const &);
template void BSTGlobalEvent::Notify<DisplayFatigueWarningEvent>(DisplayFatigueWarningEvent const &);
template void BSTGlobalEvent::Notify<PlayerSetWeaponStateEvent>(PlayerSetWeaponStateEvent const &);
template void BSTGlobalEvent::Notify<PlayerWeaponReloadEvent>(PlayerWeaponReloadEvent const &);
template HUDData * std::addressof<HUDData>(HUDData &);
template std::default_delete<HUDData> && std::forward<std::default_delete<HUDData>>(std::default_delete<HUDData> &);
template std::unique_ptr<HUDData, std::default_delete<HUDData>> && std::move<std::unique_ptr<HUDData, std::default_delete<HUDData>> &>(std::unique_ptr<HUDData, std::default_delete<HUDData>> &);
template BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>::BSTArrayConstIterator(BSTEventSink<ClearHUDMessagesEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDNotificationEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>::BSTArrayConstIterator(BSTEventSink<HUDPerkVaultBoyData> *const *);
template BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>::BSTArrayConstIterator(BSTEventSink<ShowHUDMessageEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::BSTArrayConstIterator(BSTEventSink<DisplayFatigueWarningEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerSetWeaponStateEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerWeaponReloadEvent> *const *);
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::BSTArrayIterator(BSTEventSink<ClearHUDMessagesEvent> **);
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::BSTArrayIterator(BSTEventSink<HUDNotificationEvent> **);
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::BSTArrayIterator(BSTEventSink<HUDPerkVaultBoyData> **);
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::BSTArrayIterator(BSTEventSink<ShowHUDMessageEvent> **);
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::BSTArrayIterator(BSTEventSink<DisplayFatigueWarningEvent> **);
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::BSTArrayIterator(BSTEventSink<PlayerSetWeaponStateEvent> **);
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::BSTArrayIterator(BSTEventSink<PlayerWeaponReloadEvent> **);
template BSTOptional<WEAPON_STATE>::BSTOptional(WEAPON_STATE const &);
template BSTValueEvent<WEAPON_STATE>::BSTValueEvent(WEAPON_STATE const &);
template NiRect<float>::NiRect(float, float, float, float);
template std::_Unique_ptr_base<HUDData, std::default_delete<HUDData>, 1>::_Unique_ptr_base(HUDData *);
template std::default_delete<HUDData>::default_delete();
template std::unique_ptr<HUDData, std::default_delete<HUDData>>::unique_ptr(HUDData *);
template BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::~BSTArrayIterator();
template BSTValueEvent<WEAPON_STATE>::~BSTValueEvent();
template std::unique_ptr<HUDData, std::default_delete<HUDData>>::~unique_ptr();
template bool BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *> const &) const;
template HUDData * std::unique_ptr<HUDData, std::default_delete<HUDData>>::operator->() const;
template BSTEventSink<ClearHUDMessagesEvent> *& BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator*() const;
template BSTEventSink<HUDNotificationEvent> *& BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::operator*() const;
template BSTEventSink<HUDPerkVaultBoyData> *& BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator*() const;
template BSTEventSink<ShowHUDMessageEvent> *& BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator*() const;
template BSTEventSink<DisplayFatigueWarningEvent> *& BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator*() const;
template BSTEventSink<PlayerSetWeaponStateEvent> *& BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator*() const;
template BSTEventSink<PlayerWeaponReloadEvent> *& BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator*() const;
template HUDData & std::unique_ptr<HUDData, std::default_delete<HUDData>>::operator*() const;
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *> & BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *> & BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *> & BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator++();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *> & BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *> & BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> & BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *> & BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator++();
template void std::default_delete<HUDData>::operator()(HUDData *) const;
template struct Emit<const NiRect<float> & (NiCamera::*)() const, &NiCamera::GetViewPort>;
template void BSTEventSource<ClearHUDMessagesEvent>::Notify(ClearHUDMessagesEvent const &);
template void BSTEventSource<HUDNotificationEvent>::Notify(HUDNotificationEvent const &);
template void BSTEventSource<HUDPerkVaultBoyData>::Notify(HUDPerkVaultBoyData const &);
template void BSTEventSource<ShowHUDMessageEvent>::Notify(ShowHUDMessageEvent const &);
template void BSTEventSource<DisplayFatigueWarningEvent>::Notify(DisplayFatigueWarningEvent const &);
template void BSTEventSource<PlayerSetWeaponStateEvent>::Notify(PlayerSetWeaponStateEvent const &);
template void BSTEventSource<PlayerWeaponReloadEvent>::Notify(PlayerWeaponReloadEvent const &);
template void std::unique_ptr<HUDData, std::default_delete<HUDData>>::_Delete();
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *> BSTArray<BSTEventSink<ClearHUDMessagesEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *> BSTArray<BSTEventSink<HUDNotificationEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *> BSTArray<BSTEventSink<HUDPerkVaultBoyData> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *> BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *> BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *> BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *> BSTArray<BSTEventSink<ClearHUDMessagesEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *> BSTArray<BSTEventSink<HUDNotificationEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *> BSTArray<BSTEventSink<HUDPerkVaultBoyData> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *> BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *> BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *> BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::end();
template std::default_delete<HUDData> & std::_Unique_ptr_base<HUDData, std::default_delete<HUDData>, 1>::get_deleter();
template HUDData * std::pointer_traits<HUDData *>::pointer_to(HUDData &);
template HUDData * std::unique_ptr<HUDData, std::default_delete<HUDData>>::release();

#ifdef BETAVERSION
template HUDData & mustDerefHelper::mustDerefT<std::unique_ptr<HUDData, std::default_delete<HUDData>>>(std::unique_ptr<HUDData, std::default_delete<HUDData>> const &, char const *);
template HUDData & mustDerefHelper::mustDerefT<HUDData>(HUDData *, char const *);
template HUDData * std::unique_ptr<HUDData, std::default_delete<HUDData>>::get() const;
#endif
