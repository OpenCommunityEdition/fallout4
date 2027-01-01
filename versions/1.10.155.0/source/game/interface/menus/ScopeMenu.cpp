#include "bsmain/setting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/scopemenu.h"
#include "game/interface/menus/scopemenu.local.h"
#include "game/interface/uimessagedata.h"
#include "shared/misc/xgamesetting.h"

namespace InterfaceStrings { const BSFixedString &QScopeMenu(); }
extern SettingT<GameSettingCollection> fScopeEnteringFadeOutSec;
namespace SendUIMessage { void ShowFaderMenu(bool, bool, float, bool, float, IFadeDoneCallback *, bool, unsigned int); }
namespace HUDMode { const HUDModeType &QScopeMenu(); }
namespace SendHUDMessage { void PushHudMode(const HUDModeType &); }

namespace ScopeMenuUtil {

FadeCallback::State FadeCallback::QState() const {
    return eState;
}

void FadeCallback::Disable() {
    spMenu = 0;
    eState = STATE_DISABLED;
}

void FadeCallback::OnFadeComplete() {
    if (bFadeInterrupted) {
        bFadeInterrupted = false;
    } else {
        switch (eState) {
        case STATE_EXITING_FADE_OUT:
            eState = STATE_EXITING_COMPLETE;
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QScopeMenu(), UIMT_HIDE);
            break;
        case STATE_ENTERING_FADE_OUT:
            eState = STATE_SCOPE_SHOWN;
            break;
        case STATE_ENTERING_FADE_IN:
            eState = STATE_ENTERING_FADE_OUT;
            if (spMenu)
                spMenu->OnEnteringFade();
            SendUIMessage::ShowFaderMenu(false, true, fScopeEnteringFadeOutSec.Float(), false, 0.0f, this, false, 1);
            SendHUDMessage::PushHudMode(HUDMode::QScopeMenu());
            break;
        }
    }
}

}  // namespace ScopeMenuUtil
