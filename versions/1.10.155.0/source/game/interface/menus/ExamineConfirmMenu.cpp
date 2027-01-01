#include "bsmenu/imenu.h"
#include "game/interface/menus/examineconfirmmenu.h"

namespace nsExamineConfirmMenu { extern bool LastResult; }

bool ExamineConfirmMenu::QLastResult() {
    return nsExamineConfirmMenu::LastResult;
}

ExamineConfirmMenu::InitData::InitData(const char *apConfirmQuestion, const char *apButtonLabel, bool aHasCancelButton) :
                                       ConfirmQuestion(apConfirmQuestion), ButtonLabel(apButtonLabel),
                                       ConfirmType(ExamineConfirmMenu::CONFIRM_SIMPLE), HasCancelButton(aHasCancelButton) {}

ExamineConfirmMenu::~ExamineConfirmMenu() {}

void ExamineConfirmMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onAcceptPress", 0);
    MapCodeMethodToASFunction("onCancelPress", 1);
}

void ExamineConfirmMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

void ExamineConfirmMenu::SetConfirmCallback(ExamineConfirmMenu::ICallback *apCallback) {
    delete pConfirmCallback;
    pConfirmCallback = apCallback;
    ConfirmDebounce = apCallback != 0;
}
