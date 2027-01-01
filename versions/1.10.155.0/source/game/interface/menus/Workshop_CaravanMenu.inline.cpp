// The inline functions and templates of headers that the original's compiler wrote out for Workshop_CaravanMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsWS_Caravan { class __declspec(dllexport) MessageData; }
namespace BSScript { class __declspec(dllexport) Variable; }

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/workshop_caravanmenu.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/world/bgslocation.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(nsWS_Caravan::MessageData *, std::default_delete<nsWS_Caravan::MessageData>);
template std::default_delete<BSGFxShaderFXTarget>::default_delete(std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu> const &, void **);
template std::default_delete<UIMessage>::default_delete(std::default_delete<nsWS_Caravan::MessageData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> &&, void **);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator=<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>(std::unique_ptr<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>> &&);
template void UIMessageQueue::AddMessage<nsWS_Caravan::MessageData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> &);
template std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> UIMessageDataFactory::CreateT<nsWS_Caravan::MessageData>();
template nsWS_Caravan::MessageData * std::addressof<nsWS_Caravan::MessageData>(nsWS_Caravan::MessageData &);
template std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu> && std::forward<std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>(std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu> &);
template std::default_delete<nsWS_Caravan::MessageData> && std::forward<std::default_delete<nsWS_Caravan::MessageData>>(std::default_delete<nsWS_Caravan::MessageData> &);
template std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> && std::move<std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> &>(std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> &);
template TMenuFactory<Workshop_CaravanMenu, g_pWorkshop_CaravanMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>, 1>::_Unique_ptr_base(Workshop_CaravanMenu::FXWorkshopCaravanMenu *);
template std::_Unique_ptr_base<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>, 1>::_Unique_ptr_base(nsWS_Caravan::MessageData *);
template std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>::default_delete();
template std::default_delete<nsWS_Caravan::MessageData>::default_delete();
template std::unique_ptr<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>::unique_ptr(Workshop_CaravanMenu::FXWorkshopCaravanMenu *);
template std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::unique_ptr(nsWS_Caravan::MessageData *);
template std::unique_ptr<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>::~unique_ptr();
template std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::~unique_ptr();
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSScript::IVirtualMachine *);
template bool BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::IVirtualMachine const *) const;
template bool BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::IVirtualMachine const *) const;
template nsWS_Caravan::MessageData * std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::operator->() const;
template nsWS_Caravan::MessageData & std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::operator*() const;
template void std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>::operator()(Workshop_CaravanMenu::FXWorkshopCaravanMenu *) const;
template void std::default_delete<nsWS_Caravan::MessageData>::operator()(nsWS_Caravan::MessageData *) const;
template IMenu * TMenuFactory<Workshop_CaravanMenu, g_pWorkshop_CaravanMenuNameA>::CreateMenu(UIMessage const &);
template BSScript::Variable BSScript::TypeTraits<BGSLocation const *>::CreateVarFromValue(BGSLocation const *, BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSLocation const *>::QTypeInfo(BSScript::IVirtualMachine &);
template void std::unique_ptr<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>::_Delete();
template void std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::_Delete();
template std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu> & std::_Unique_ptr_base<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>, 1>::get_deleter();
template std::default_delete<nsWS_Caravan::MessageData> & std::_Unique_ptr_base<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>, 1>::get_deleter();
template nsWS_Caravan::MessageData * std::pointer_traits<nsWS_Caravan::MessageData *>::pointer_to(nsWS_Caravan::MessageData &);
template Workshop_CaravanMenu::FXWorkshopCaravanMenu * std::unique_ptr<Workshop_CaravanMenu::FXWorkshopCaravanMenu, std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu>>::release();
template nsWS_Caravan::MessageData * std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::release();

#ifdef BETAVERSION
template nsWS_Caravan::MessageData & mustDerefHelper::mustDerefT<std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>>(std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>> const &, char const *);
template nsWS_Caravan::MessageData & mustDerefHelper::mustDerefT<nsWS_Caravan::MessageData>(nsWS_Caravan::MessageData *, char const *);
template nsWS_Caravan::MessageData * std::unique_ptr<nsWS_Caravan::MessageData, std::default_delete<nsWS_Caravan::MessageData>>::get() const;
#endif
