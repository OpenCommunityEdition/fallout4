// The inline functions and templates of headers that the original's compiler wrote out for PromptMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PromptMenuData;
class __declspec(dllexport) IPromptMenuRequest;
class __declspec(dllexport) IMenu;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoreenums.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/promptmenu.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

template void UIMessageQueue::AddMessage<UIMessage>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<UIMessage, std::default_delete<UIMessage>> &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[36]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[36]);
template BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IPromptMenuRequest *);
template TMenuFactory<PromptMenu, g_pPromptMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(UIMessage *);
template std::default_delete<UIMessage>::default_delete();
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(UIMessage *);
template BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(IPromptMenuRequest *);
template bool BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(IPromptMenuRequest const *) const;
template bool BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=(IPromptMenuRequest const *) const;
template IPromptMenuRequest * BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template UIMessage & std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::operator*() const;
template IPromptMenuRequest * BSTSmartPointerIntrusiveRefCount<IPromptMenuRequest>::Acquire(IPromptMenuRequest *);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData() const;
template IMenu * TMenuFactory<PromptMenu, g_pPromptMenuNameA>::CreateMenu(UIMessage const &);
template bool BSTValueEventSink<SaveLoadMessageStringEvent>::GetEventReceived(GetEventReceivedAction);
template IPromptMenuRequest * BSTSmartPointer<IPromptMenuRequest, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSTSmartPointerIntrusiveRefCount<IPromptMenuRequest>::Release(IPromptMenuRequest *);
