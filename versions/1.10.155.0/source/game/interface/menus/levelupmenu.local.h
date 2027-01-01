#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/promptmenu.h"

class BSInputEnableLayer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace nsLevelUpMenu {

enum SWF_PIPBOY_CODE_FUNCS {
    SPCF_REGISTER_PERK_GRID_COMPONENTS,
    SPCF_PLAY_SOUND,
    SPCF_PLAY_ZOOM_SOUND,
    SPCF_PLAY_PERK_SOUND,
    SPCF_STOP_PERK_SOUND,
    SPCF_GET_PERK_INFO_BY_RANK,
    SPCF_GET_XP_INFO,
    SPCF_SELECT_PERK,
    SPCF_ON_GRID_ADDED_TO_STAGE,
    SPCF_CLOSE_MENU,
};

class LevelUpPromptRequest : public IPromptMenuRequest {
public:
    LevelUpPromptRequest();
    virtual void onPromptPressed();
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x28
};

}  // namespace nsLevelUpMenu
