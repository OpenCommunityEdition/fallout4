// The inline functions and templates of headers that the original's compiler wrote out for SendHUDMessage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DisplayFatigueWarningEvent;
struct __declspec(dllexport) HUDPerkVaultBoyData;
class __declspec(dllexport) PlayerSetWeaponStateEvent;
class __declspec(dllexport) PlayerWeaponReloadEvent;
class __declspec(dllexport) HUDModeType;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "shared/misc/enums.h"

template void BSTGlobalEvent::Notify<ClearHUDMessagesEvent>(ClearHUDMessagesEvent const &);
template void BSTGlobalEvent::Notify<HUDNotificationEvent>(HUDNotificationEvent const &);
template void BSTGlobalEvent::Notify<HUDPerkVaultBoyData>(HUDPerkVaultBoyData const &);
template void BSTGlobalEvent::Notify<ShowHUDMessageEvent>(ShowHUDMessageEvent const &);
template void BSTGlobalEvent::Notify<DisplayFatigueWarningEvent>(DisplayFatigueWarningEvent const &);
template void BSTGlobalEvent::Notify<PlayerSetWeaponStateEvent>(PlayerSetWeaponStateEvent const &);
template void BSTGlobalEvent::Notify<PlayerWeaponReloadEvent>(PlayerWeaponReloadEvent const &);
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
template BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>::~BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>();
template BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>::~BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>();
template BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>::~BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>();
template BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>::~BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>();
template BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::~BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>();
template BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::~BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>();
template BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::~BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>();
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::~BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::~BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::~BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::~BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::~BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::~BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::~BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>();
template BSTValueEvent<WEAPON_STATE>::~BSTValueEvent<WEAPON_STATE>();
template bool BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ClearHUDMessagesEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDNotificationEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDPerkVaultBoyData> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowHUDMessageEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DisplayFatigueWarningEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerWeaponReloadEvent> *> const &) const;
template BSTEventSink<ClearHUDMessagesEvent> *& BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator*() const;
template BSTEventSink<HUDNotificationEvent> *& BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::operator*() const;
template BSTEventSink<HUDPerkVaultBoyData> *& BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator*() const;
template BSTEventSink<ShowHUDMessageEvent> *& BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator*() const;
template BSTEventSink<DisplayFatigueWarningEvent> *& BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator*() const;
template BSTEventSink<PlayerSetWeaponStateEvent> *& BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator*() const;
template BSTEventSink<PlayerWeaponReloadEvent> *& BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *> & BSTArrayIterator<BSTEventSink<ClearHUDMessagesEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *> & BSTArrayIterator<BSTEventSink<HUDNotificationEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *> & BSTArrayIterator<BSTEventSink<HUDPerkVaultBoyData> *>::operator++();
template BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *> & BSTArrayIterator<BSTEventSink<ShowHUDMessageEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *> & BSTArrayIterator<BSTEventSink<DisplayFatigueWarningEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *> & BSTArrayIterator<BSTEventSink<PlayerSetWeaponStateEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *> & BSTArrayIterator<BSTEventSink<PlayerWeaponReloadEvent> *>::operator++();
template void BSTEventSource<ClearHUDMessagesEvent>::Notify(ClearHUDMessagesEvent const &);
template void BSTEventSource<HUDNotificationEvent>::Notify(HUDNotificationEvent const &);
template void BSTEventSource<HUDPerkVaultBoyData>::Notify(HUDPerkVaultBoyData const &);
template void BSTEventSource<ShowHUDMessageEvent>::Notify(ShowHUDMessageEvent const &);
template void BSTEventSource<DisplayFatigueWarningEvent>::Notify(DisplayFatigueWarningEvent const &);
template void BSTEventSource<PlayerSetWeaponStateEvent>::Notify(PlayerSetWeaponStateEvent const &);
template void BSTEventSource<PlayerWeaponReloadEvent>::Notify(PlayerWeaponReloadEvent const &);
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
