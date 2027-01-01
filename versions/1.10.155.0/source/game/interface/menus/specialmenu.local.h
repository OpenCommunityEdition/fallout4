#pragma once
#include "game/interface/uimessagedata.h"

namespace Scaleform { namespace GFx { class Value; }}

namespace nsSPECIALMenu {

enum SWF_CODE_FUNCS {
    SCF_INIT_MENU,
    SCF_MOD_VALUE,
    SCF_START_EDIT_TEXT,
    SCF_END_EDIT_TEXT,
    SCF_TRY_CLOSE_MENU,
    SCF_PLAY_SOUND,
    SCF_PLAY_PERK_SOUND,
    SCF_STOP_PERK_SOUND,
    SCF_CONFIRM_RESET_POINTS,
};

class ConfirmResetPointsCallback : public IMessageBoxCallback {
public:
    ConfirmResetPointsCallback(Scaleform::GFx::Value & arMenuObj);
    virtual void operator()(char acButtonPressed);
    Scaleform::GFx::Value & rMenuObj;  // 0x10
};

}  // namespace nsSPECIALMenu
