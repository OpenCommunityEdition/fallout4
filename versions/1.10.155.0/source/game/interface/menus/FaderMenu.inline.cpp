// The inline functions and templates of headers that the original's compiler wrote out for FaderMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) FaderMenuDisplayState;
struct __declspec(dllexport) FaderData;
class __declspec(dllexport) FaderMenu;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/fadermenu.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template FaderData * BSBetaDyncast<FaderData *, IUIMessageData *>(IUIMessageData *);
template void BSTGlobalEvent::Notify<FaderMenuDisplayState>(FaderMenuDisplayState const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<FaderMenuDisplayState>>(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<FaderMenuDisplayState>>(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> *);
template BSTArrayConstIterator<BSTEventSink<FaderMenuDisplayState> *>::BSTArrayConstIterator(BSTEventSink<FaderMenuDisplayState> *const *);
template BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *>::BSTArrayIterator(BSTEventSink<FaderMenuDisplayState> **);
template BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>::BSTEventSink();
template BSTOptional<NiColorA>::BSTOptional(NiColorA const &);
template BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTValueEvent<NiColorA>::BSTValueEvent(NiColorA const &);
template BSTValueEvent<NiColorA>::BSTValueEvent();
template BSTValueEventSource<FaderMenuDisplayState>::BSTValueEventSource();
template TMenuFactory<FaderMenu, g_pFaderMenuNameA>::TMenuFactory(void (*)());
template BSTArrayConstIterator<BSTEventSink<FaderMenuDisplayState> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>::~BSTEventSink();
template BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTValueEvent<NiColorA>::~BSTValueEvent();
template BSTValueEventSource<FaderMenuDisplayState>::~BSTValueEventSource();
template BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::operator=(IFadeDoneCallback *);
template bool BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSTEventSink<FaderMenuDisplayState> *>::operator!=(BSTArrayConstIterator<BSTEventSink<FaderMenuDisplayState> *> const &) const;
template IFadeDoneCallback * BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTEventSink<FaderMenuDisplayState> *& BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *> & BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *>::operator++();
template IFadeDoneCallback * BSTSmartPointerIntrusiveRefCount<IFadeDoneCallback>::Acquire(IFadeDoneCallback *);
template void BSTValueEventSource<FaderMenuDisplayState>::BroadcastEvent();
template void BSTValueEventSource<FaderMenuDisplayState>::ClearValue();
template void BSTValueEventSource<FaderMenuDisplayState>::ClearValueIfHasValue();
template IMenu * TMenuFactory<FaderMenu, g_pFaderMenuNameA>::CreateMenu(UIMessage const &);
template bool BSTOptional<NiColorA>::IsEqualValue(NiColorA const &) const;
template void BSTEventSource<FaderMenuDisplayState>::Notify(FaderMenuDisplayState const &);
template BSEventNotifyControl BSTValueEventSource<FaderMenuDisplayState>::ProcessEvent(BSTValueRequestEvent<FaderMenuDisplayState> const &, BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState>> *);
template void BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> *);
template void BSTSmartPointerIntrusiveRefCount<IFadeDoneCallback>::Release(IFadeDoneCallback *);
template bool BSTOptional<NiColorA>::SetValueIfDifferent(NiColorA const &);
template bool BSTValueEventSource<FaderMenuDisplayState>::SetValueIfDifferent(NiColorA const &);
template void BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> *);
template BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *> BSTArray<BSTEventSink<FaderMenuDisplayState> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<FaderMenuDisplayState> *> BSTArray<BSTEventSink<FaderMenuDisplayState> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template FaderData & mustDerefHelper::mustDerefT<FaderData>(FaderData *, char const *);
#endif
