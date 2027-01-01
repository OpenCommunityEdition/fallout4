#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "scaleform/gfx/gfx_player.h"

namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
namespace nsExamineConfirmMenu { extern bool LastResult; }

bool ExamineConfirmMenu::QLastResult() {
    return nsExamineConfirmMenu::LastResult;
}

ExamineConfirmMenu::InitData::InitData(const char *apConfirmQuestion, const char *apButtonLabel, bool aHasCancelButton) :
                                       ConfirmQuestion(apConfirmQuestion), ButtonLabel(apButtonLabel),
                                       ConfirmType(ExamineConfirmMenu::CONFIRM_SIMPLE), HasCancelButton(aHasCancelButton) {}

ExamineConfirmMenu::ExamineConfirmMenu(const UIMessage &) {
    SetFlag(0x8419);
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, "ExamineConfirmMenu", "root1.Menu_mc",
        Scaleform::GFx::Movie::SM_NoBorder, 0.0f);
    ucDepthPriority = 17;
    nsExamineConfirmMenu::LastResult = false;
    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}

ExamineConfirmMenu::~ExamineConfirmMenu() {}

void ExamineConfirmMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onAcceptPress", 0);
    MapCodeMethodToASFunction("onCancelPress", 1);
}

void ExamineConfirmMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

bool ExamineConfirmMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    if (operator!=(const_cast<InputEvent *>(apEvent)->QUserEvent(), UserEvents::QLeftStick())) {
        if (operator!=(const_cast<InputEvent *>(apEvent)->QUserEvent(), UserEvents::QAccept())) {
            if (apEvent->QEventType() || operator!=(static_cast<const IDEvent *>(apEvent)->QRawUserEvent(), UserEvents::QActivate())) {
                if (const_cast<InputEvent *>(apEvent)->QUserEvent() != UserEvents::QCancel())
                    return false;
            }
        }
    }
    return true;
}

void ExamineConfirmMenu::SetConfirmCallback(ExamineConfirmMenu::ICallback *apCallback) {
    delete pConfirmCallback;
    pConfirmCallback = apCallback;
    ConfirmDebounce = apCallback != 0;
}
