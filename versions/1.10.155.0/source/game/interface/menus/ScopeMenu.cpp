#include "bscore/bstimer.h"
#include "bsmain/setting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/scopemenu.h"
#include "game/interface/menus/scopemenu.local.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/combatformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobjectweap.h"

extern BGSDefaultObject IronSightsSoundDefaultIn;
extern BGSDefaultObject IronSightsSoundDefaultOut;
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel); }
static const ScopeMenuUtil::KeywordSoundData IronSightsSoundData[6];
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

void ScopeMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    if (pPlayer->QSteadyingWeapon()) {
        pPlayer->ModActorValue(AVM_DAMAGE, pPlayer->GetActionCostActorValue(), CombatFormulas::CalcScopeSteadyActionPointDrain(*pPlayer,
            appTimer.QDeltaSeconds()));
        if (pPlayer->GetActorValue(pPlayer->GetActionCostActorValue()) <= 0.0f) {
            pPlayer->HeavyBreath(DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND, false);
            pPlayer->SetSteadyingWeapon(false);
        }
    }
}

void ScopeMenu::PlayIronSightsSound(const TESObjectWEAP &arWeapon, ScopeMenu::ScopeReason aeReason) {
    BGSDefaultObject *pironSightsSound = 0;
    for (unsigned int i = 0; i < 6 && !pironSightsSound; ++i) {
        if (arWeapon.HasKeyword(static_cast<const BGSKeyword *>(IronSightsSoundData[i].pKeyword->QForm()), 0)) {
            if (!aeReason)
                pironSightsSound = IronSightsSoundData[i].pSoundIn;
            else
                pironSightsSound = IronSightsSoundData[i].pSoundOut;
        }
    }
    if (!pironSightsSound)
        pironSightsSound = !aeReason ? &IronSightsSoundDefaultIn : &IronSightsSoundDefaultOut;
    const BGSSoundDescriptorForm *pDescriptor = static_cast<const BGSSoundDescriptorForm *>(pironSightsSound->QForm());
    if (pDescriptor)
        UIUtils::PlayMenuSound(pDescriptor, true);
}
