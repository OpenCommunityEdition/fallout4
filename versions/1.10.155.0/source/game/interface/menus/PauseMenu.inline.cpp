// The inline functions and templates of headers that the original's compiler wrote out for PauseMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) StartMenuBase;
class __declspec(dllexport) VatsEffectControl;
class __declspec(dllexport) BGSMessage;
class __declspec(dllexport) Main;
class __declspec(dllexport) UISaveLoadManager;

#include <memory>
#include <xmemory0>
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsuimessagedata.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template BSUIMessageData * std::addressof<BSUIMessageData>(BSUIMessageData &);
template std::default_delete<BSUIMessageData> && std::forward<std::default_delete<BSUIMessageData>>(std::default_delete<BSUIMessageData> &);
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> && std::move<std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &>(std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>> &);
template std::_Unique_ptr_base<BSUIMessageData, std::default_delete<BSUIMessageData>, 1>::_Unique_ptr_base(BSUIMessageData *);
template std::default_delete<BSUIMessageData>::default_delete<BSUIMessageData>();
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::unique_ptr(BSUIMessageData *);
template std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::~unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>();
template BSUIMessageData * std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::operator->() const;
template BSUIMessageData & std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::operator*() const;
template void std::default_delete<BSUIMessageData>::operator()(BSUIMessageData *) const;
template void BSTOptional<DifficultyLevel>::ClearValue();
template void BSTOptional<DifficultyLevel>::DestructValue();
template void BSTOptional<DifficultyLevel>::OnDestructed();
template void * BSTOptional<DifficultyLevel>::QBuffer();
template bool BSTOptional<DifficultyLevel>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::QInitialized();
template DifficultyLevel & BSTOptional<DifficultyLevel>::QValue();
template void std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::_Delete();
template std::default_delete<BSUIMessageData> & std::_Unique_ptr_base<BSUIMessageData, std::default_delete<BSUIMessageData>, 1>::get_deleter();
template BSUIMessageData * std::pointer_traits<BSUIMessageData *>::pointer_to(BSUIMessageData &);
template BSUIMessageData * std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData>>::release();
