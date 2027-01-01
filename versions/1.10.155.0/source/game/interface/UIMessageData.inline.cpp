// The inline functions and templates of headers that the original's compiler wrote out for UIMessageData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DialogueMenuUtils { class __declspec(dllexport) DialogueMessageData; }
struct __declspec(dllexport) FaderData;
class __declspec(dllexport) InventoryUpdateEvent;
class __declspec(dllexport) InventoryUpdateData;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/uimessagedata.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(FaderData *, std::default_delete<FaderData>);
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(DialogueMenuUtils::DialogueMessageData *, std::default_delete<DialogueMenuUtils::DialogueMessageData>);
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(LoadingMenuData *, std::default_delete<LoadingMenuData>);
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(RefHandleUIData *, std::default_delete<RefHandleUIData>);
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(TESFormUIData *, std::default_delete<TESFormUIData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<FaderData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<FaderData, std::default_delete<FaderData>> &&, void **);
template std::default_delete<UIMessage>::default_delete(std::default_delete<DialogueMenuUtils::DialogueMessageData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> &&, void **);
template std::default_delete<UIMessage>::default_delete(std::default_delete<LoadingMenuData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> &&, void **);
template std::default_delete<UIMessage>::default_delete(std::default_delete<RefHandleUIData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> &&, void **);
template std::default_delete<UIMessage>::default_delete(std::default_delete<TESFormUIData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> &&, void **);
template void UIMessageQueue::AddMessage<FaderData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<FaderData, std::default_delete<FaderData>> &);
template void UIMessageQueue::AddMessage<DialogueMenuUtils::DialogueMessageData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> &);
template void UIMessageQueue::AddMessage<LoadingMenuData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> &);
template void UIMessageQueue::AddMessage<RefHandleUIData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> &);
template void UIMessageQueue::AddMessage<TESFormUIData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> &);
template std::unique_ptr<FaderData, std::default_delete<FaderData>> UIMessageDataFactory::CreateT<FaderData>();
template std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> UIMessageDataFactory::CreateT<DialogueMenuUtils::DialogueMessageData>();
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> UIMessageDataFactory::CreateT<InventoryUpdateData>();
template std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> UIMessageDataFactory::CreateT<LoadingMenuData>();
template std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> UIMessageDataFactory::CreateT<RefHandleUIData>();
template std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> UIMessageDataFactory::CreateT<TESFormUIData>();
template void BSTGlobalEvent::Notify<InventoryUpdateEvent>(InventoryUpdateEvent const &);
template FaderData * std::addressof<FaderData>(FaderData &);
template DialogueMenuUtils::DialogueMessageData * std::addressof<DialogueMenuUtils::DialogueMessageData>(DialogueMenuUtils::DialogueMessageData &);
template LoadingMenuData * std::addressof<LoadingMenuData>(LoadingMenuData &);
template RefHandleUIData * std::addressof<RefHandleUIData>(RefHandleUIData &);
template TESFormUIData * std::addressof<TESFormUIData>(TESFormUIData &);
template std::default_delete<FaderData> && std::forward<std::default_delete<FaderData>>(std::default_delete<FaderData> &);
template std::default_delete<DialogueMenuUtils::DialogueMessageData> && std::forward<std::default_delete<DialogueMenuUtils::DialogueMessageData>>(std::default_delete<DialogueMenuUtils::DialogueMessageData> &);
template std::default_delete<LoadingMenuData> && std::forward<std::default_delete<LoadingMenuData>>(std::default_delete<LoadingMenuData> &);
template std::default_delete<RefHandleUIData> && std::forward<std::default_delete<RefHandleUIData>>(std::default_delete<RefHandleUIData> &);
template std::default_delete<TESFormUIData> && std::forward<std::default_delete<TESFormUIData>>(std::default_delete<TESFormUIData> &);
template std::unique_ptr<FaderData, std::default_delete<FaderData>> && std::move<std::unique_ptr<FaderData, std::default_delete<FaderData>> &>(std::unique_ptr<FaderData, std::default_delete<FaderData>> &);
template std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> && std::move<std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> &>(std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> &);
template std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> && std::move<std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> &>(std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> &);
template std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> && std::move<std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> &>(std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> &);
template std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> && std::move<std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> &>(std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> &);
template BSTArrayConstIterator<BSTEventSink<InventoryUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<InventoryUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *>::BSTArrayIterator(BSTEventSink<InventoryUpdateEvent> **);
template BSTSmartPointer<IFadeDoneCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IFadeDoneCallback *);
template std::_Unique_ptr_base<FaderData, std::default_delete<FaderData>, 1>::_Unique_ptr_base(FaderData *);
template std::_Unique_ptr_base<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>, 1>::_Unique_ptr_base(DialogueMenuUtils::DialogueMessageData *);
template std::_Unique_ptr_base<LoadingMenuData, std::default_delete<LoadingMenuData>, 1>::_Unique_ptr_base(LoadingMenuData *);
template std::_Unique_ptr_base<RefHandleUIData, std::default_delete<RefHandleUIData>, 1>::_Unique_ptr_base(RefHandleUIData *);
template std::_Unique_ptr_base<TESFormUIData, std::default_delete<TESFormUIData>, 1>::_Unique_ptr_base(TESFormUIData *);
template std::default_delete<FaderData>::default_delete();
template std::default_delete<DialogueMenuUtils::DialogueMessageData>::default_delete();
template std::default_delete<LoadingMenuData>::default_delete();
template std::default_delete<RefHandleUIData>::default_delete();
template std::default_delete<TESFormUIData>::default_delete();
template std::unique_ptr<FaderData, std::default_delete<FaderData>>::unique_ptr(FaderData *);
template std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::unique_ptr(DialogueMenuUtils::DialogueMessageData *);
template std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::unique_ptr(LoadingMenuData *);
template std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::unique_ptr(RefHandleUIData *);
template std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::unique_ptr(TESFormUIData *);
template BSTArrayConstIterator<BSTEventSink<InventoryUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *>::~BSTArrayIterator();
template std::unique_ptr<FaderData, std::default_delete<FaderData>>::~unique_ptr();
template std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::~unique_ptr();
template std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::~unique_ptr();
template std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::~unique_ptr();
template std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::~unique_ptr();
template bool BSTArrayConstIterator<BSTEventSink<InventoryUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InventoryUpdateEvent> *> const &) const;
template FaderData * std::unique_ptr<FaderData, std::default_delete<FaderData>>::operator->() const;
template DialogueMenuUtils::DialogueMessageData * std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::operator->() const;
template LoadingMenuData * std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::operator->() const;
template RefHandleUIData * std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::operator->() const;
template TESFormUIData * std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::operator->() const;
template BSTEventSink<InventoryUpdateEvent> *& BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *>::operator*() const;
template FaderData & std::unique_ptr<FaderData, std::default_delete<FaderData>>::operator*() const;
template DialogueMenuUtils::DialogueMessageData & std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::operator*() const;
template LoadingMenuData & std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::operator*() const;
template RefHandleUIData & std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::operator*() const;
template TESFormUIData & std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::operator*() const;
template BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *> & BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *>::operator++();
template void std::default_delete<FaderData>::operator()(FaderData *) const;
template void std::default_delete<DialogueMenuUtils::DialogueMessageData>::operator()(DialogueMenuUtils::DialogueMessageData *) const;
template void std::default_delete<LoadingMenuData>::operator()(LoadingMenuData *) const;
template void std::default_delete<RefHandleUIData>::operator()(RefHandleUIData *) const;
template void std::default_delete<TESFormUIData>::operator()(TESFormUIData *) const;
template void BSTEventSource<InventoryUpdateEvent>::Notify(InventoryUpdateEvent const &);
template void std::unique_ptr<FaderData, std::default_delete<FaderData>>::_Delete();
template void std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::_Delete();
template void std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::_Delete();
template void std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::_Delete();
template void std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::_Delete();
template BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *> BSTArray<BSTEventSink<InventoryUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<InventoryUpdateEvent> *> BSTArray<BSTEventSink<InventoryUpdateEvent> *, BSTArrayHeapAllocator>::end();
template std::default_delete<FaderData> & std::_Unique_ptr_base<FaderData, std::default_delete<FaderData>, 1>::get_deleter();
template std::default_delete<DialogueMenuUtils::DialogueMessageData> & std::_Unique_ptr_base<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>, 1>::get_deleter();
template std::default_delete<LoadingMenuData> & std::_Unique_ptr_base<LoadingMenuData, std::default_delete<LoadingMenuData>, 1>::get_deleter();
template std::default_delete<RefHandleUIData> & std::_Unique_ptr_base<RefHandleUIData, std::default_delete<RefHandleUIData>, 1>::get_deleter();
template std::default_delete<TESFormUIData> & std::_Unique_ptr_base<TESFormUIData, std::default_delete<TESFormUIData>, 1>::get_deleter();
template FaderData * std::pointer_traits<FaderData *>::pointer_to(FaderData &);
template DialogueMenuUtils::DialogueMessageData * std::pointer_traits<DialogueMenuUtils::DialogueMessageData *>::pointer_to(DialogueMenuUtils::DialogueMessageData &);
template LoadingMenuData * std::pointer_traits<LoadingMenuData *>::pointer_to(LoadingMenuData &);
template RefHandleUIData * std::pointer_traits<RefHandleUIData *>::pointer_to(RefHandleUIData &);
template TESFormUIData * std::pointer_traits<TESFormUIData *>::pointer_to(TESFormUIData &);
template FaderData * std::unique_ptr<FaderData, std::default_delete<FaderData>>::release();
template DialogueMenuUtils::DialogueMessageData * std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::release();
template LoadingMenuData * std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::release();
template RefHandleUIData * std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::release();
template TESFormUIData * std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::release();

#ifdef BETAVERSION
template FaderData & mustDerefHelper::mustDerefT<std::unique_ptr<FaderData, std::default_delete<FaderData>>>(std::unique_ptr<FaderData, std::default_delete<FaderData>> const &, char const *);
template DialogueMenuUtils::DialogueMessageData & mustDerefHelper::mustDerefT<std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>>(std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>> const &, char const *);
template LoadingMenuData & mustDerefHelper::mustDerefT<std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>>(std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>> const &, char const *);
template RefHandleUIData & mustDerefHelper::mustDerefT<std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>>(std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>> const &, char const *);
template TESFormUIData & mustDerefHelper::mustDerefT<std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>>(std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>> const &, char const *);
template DialogueMenuUtils::DialogueMessageData & mustDerefHelper::mustDerefT<DialogueMenuUtils::DialogueMessageData>(DialogueMenuUtils::DialogueMessageData *, char const *);
template LoadingMenuData & mustDerefHelper::mustDerefT<LoadingMenuData>(LoadingMenuData *, char const *);
template RefHandleUIData & mustDerefHelper::mustDerefT<RefHandleUIData>(RefHandleUIData *, char const *);
template TESFormUIData & mustDerefHelper::mustDerefT<TESFormUIData>(TESFormUIData *, char const *);
template FaderData * std::unique_ptr<FaderData, std::default_delete<FaderData>>::get() const;
template DialogueMenuUtils::DialogueMessageData * std::unique_ptr<DialogueMenuUtils::DialogueMessageData, std::default_delete<DialogueMenuUtils::DialogueMessageData>>::get() const;
template LoadingMenuData * std::unique_ptr<LoadingMenuData, std::default_delete<LoadingMenuData>>::get() const;
template RefHandleUIData * std::unique_ptr<RefHandleUIData, std::default_delete<RefHandleUIData>>::get() const;
template TESFormUIData * std::unique_ptr<TESFormUIData, std::default_delete<TESFormUIData>>::get() const;
#endif
