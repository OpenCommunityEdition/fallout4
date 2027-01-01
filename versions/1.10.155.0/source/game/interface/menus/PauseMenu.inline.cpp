// The inline functions and templates of headers that the original's compiler wrote out for PauseMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSUIMessageData;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) StartMenuBase;
class __declspec(dllexport) VatsEffectControl;
class __declspec(dllexport) UI;
class __declspec(dllexport) BGSMessage;
class __declspec(dllexport) Main;
class __declspec(dllexport) UISaveLoadManager;
class __declspec(dllexport) PlayerCharacter;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/playercharacter.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/menus/pausemenu.h"
#include "game/interface/menus/pausemenu.local.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(BSUIMessageData *, std::default_delete<BSUIMessageData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<BSUIMessageData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &&, void **);
template void UIMessageQueue::AddMessage<BSUIMessageData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &);
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> UIMessageDataFactory::CreateT<BSUIMessageData>();
template void BGSListForm::ForEachInList<nsPauseMenu::PopulateHelpFunctor>(nsPauseMenu::PopulateHelpFunctor &);
template BSUIMessageData * std::addressof<BSUIMessageData>(BSUIMessageData &);
template std::default_delete<BSUIMessageData> && std::forward<std::default_delete<BSUIMessageData>>(std::default_delete<BSUIMessageData> &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[25]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[25]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[33]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[33]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[43]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[43]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[45]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[45]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[48]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[48]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[55]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[55]);
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> && std::move<std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &>(std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &);
template TMenuFactory<PauseMenu, g_pPauseMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<BSUIMessageData, std::default_delete<BSUIMessageData>, 1>::_Unique_ptr_base(BSUIMessageData *);
template std::default_delete<BSUIMessageData>::default_delete();
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::unique_ptr(BSUIMessageData *);
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::~unique_ptr();
template BSUIMessageData * std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::operator->() const;
template BSUIMessageData & std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::operator*() const;
template void std::default_delete<BSUIMessageData>::operator()(BSUIMessageData *) const;
template void BSTOptional<DifficultyLevel>::ClearValue();
template IMenu * TMenuFactory<PauseMenu, g_pPauseMenuNameA>::CreateMenu(UIMessage const &);
template void BSTOptional<DifficultyLevel>::DestructValue();
template void BSTOptional<DifficultyLevel>::OnDestructed();
template void * BSTOptional<DifficultyLevel>::QBuffer();
template bool BSTOptional<DifficultyLevel>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::QInitialized();
template BackgroundScreenModel & BSTSingletonSDM<BackgroundScreenModel, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BackgroundScreenModel & BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::QInstance();
template DifficultyLevel & BSTOptional<DifficultyLevel>::QValue();
template void std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::_Delete();
template std::default_delete<BSUIMessageData> & std::_Unique_ptr_base<BSUIMessageData, std::default_delete<BSUIMessageData>, 1>::get_deleter();
template BSUIMessageData * std::pointer_traits<BSUIMessageData *>::pointer_to(BSUIMessageData &);
template BSUIMessageData * std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::release();

#ifdef BETAVERSION
template BSUIMessageData & mustDerefHelper::mustDerefT<std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>>(std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> const &, char const *);
template BSUIMessageData & mustDerefHelper::mustDerefT<BSUIMessageData>(BSUIMessageData *, char const *);
template BSUIMessageData * std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::get() const;
#endif
